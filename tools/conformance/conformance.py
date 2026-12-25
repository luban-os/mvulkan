"""Khronos' conformance tests by a card's own driver and by mvulkan over it: a sample, and what passes by the one and not by the other.

    python3 conformance.py <directory of deqp-vk> <vk-default of the mustpass lists> [--of 100] [--seed 1] [--jobs 4] [--only <expression>]

VK_DRIVER_FILES names the card's driver and OPENHAL_GPU the provider, as for the tests; MVULKAN_ICD is the manifest tools/icd.sh
writes. One case of every `--of` is taken from each list. The answer is 1 where a case passes directly and neither passes nor
is said to be unsupported by mvulkan. `--only` takes every case the expression is found in.
"""
import argparse, collections, concurrent.futures, os, pathlib, random, re, subprocess, sys, tempfile

# Video, and what the format of the commands has no name for (docs/architecture.md, Limits).
LEFT = ("video", "drm-format", "tensor", "data-graph", "dgc", "ray-", "cooperative-vector", "shader-object")
CASE, RESULT = re.compile(r"^Test case '(.*)'\.\.$"), re.compile(r"^  (\w+) \((.*)\)$")
GOOD = ("Pass", "QualityWarning", "CompatibilityWarning")
PIECE, PATIENCE = 40, 600


def there(case):
    """Of the windows only one that is of no system; and nothing of an extension the format has no name for."""
    return "shader_object" not in case and (".wsi." not in case or ".wsi.headless." in case)


def sample(lists, of, seed, only):
    chance, picked = random.Random(seed), set()
    for path in sorted(lists.rglob("*.txt")):
        if not str(path.relative_to(lists)).startswith(LEFT):
            cases = [c for c in path.read_text().split() if there(c) and (not only or re.search(only, c))]
            picked.update(cases if only else chance.sample(cases, min(len(cases), max(20, len(cases) // of))))
    return sorted(picked)


def piece(tests, env, cases):
    """The cases of one run after another: one that ends the program has crashed, and the rest goes on without it."""
    results, left = {}, list(cases)
    while left:
        with tempfile.NamedTemporaryFile("w", suffix=".txt", delete=False) as listed:
            listed.write("\n".join(left))
        with subprocess.Popen([tests / "deqp-vk", f"--deqp-caselist-file={listed.name}", "--deqp-log-filename=" + os.devnull, "--deqp-shadercache=disable"],
                              cwd=tests, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace") as run:
            try:
                text, how = run.communicate(timeout=PATIENCE)[0], "it ended the program"
            except subprocess.TimeoutExpired:
                run.kill()
                text, how = run.communicate()[0], "it did not end"
        os.unlink(listed.name)
        now = None
        for line in text.splitlines():
            if case := CASE.match(line):
                now = case[1]
            elif now and (result := RESULT.match(line)):
                results[now], now = (result[1], result[2]), None
        rest = [c for c in left if c not in results]
        if rest and (now or len(rest) == len(left)):
            stuck = now or rest[0]
            results[stuck] = ("Crash", how)
            rest.remove(stuck)
        left = rest
    return results


def carried_out(name, tests, env, cases, jobs):
    results = {}
    with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
        for some in pool.map(lambda c: piece(tests, env, c), [cases[i:i + PIECE] for i in range(0, len(cases), PIECE)]):
            results.update(some)
    print(f"{name}: {dict(collections.Counter(r[0] for r in results.values()))}", flush=True)
    return results


def main():
    ask = argparse.ArgumentParser()
    ask.add_argument("tests", type=pathlib.Path)
    ask.add_argument("lists", type=pathlib.Path)
    ask.add_argument("--of", type=int, default=100)
    ask.add_argument("--seed", type=int, default=1)
    ask.add_argument("--jobs", type=int, default=os.cpu_count())
    ask.add_argument("--only")
    asked = ask.parse_args()
    tests, driver = asked.tests.resolve(), os.environ["VK_DRIVER_FILES"]
    cases = sample(asked.lists, asked.of, asked.seed, asked.only)
    print(f"{len(cases)} cases, " + (f"those with {asked.only}" if asked.only else f"one of {asked.of} of each list, seed {asked.seed}"), flush=True)
    direct = carried_out("directly  ", tests, dict(os.environ), cases, asked.jobs)
    beside = dict(os.environ, VK_DRIVER_FILES=os.environ["MVULKAN_ICD"], OPENHAL_GPU_DRIVER_FILES=driver, MVULKAN_LOG="1")
    by_us = carried_out("by mvulkan", tests, beside, cases, asked.jobs)

    wrong = [c for c in cases if direct[c][0] in GOOD and by_us[c][0] not in GOOD + ("NotSupported",)]
    fewer = collections.Counter(by_us[c][1].split(" at ")[0] for c in cases if direct[c][0] in GOOD and by_us[c][0] == "NotSupported")
    print(f"unsupported by mvulkan alone: {sum(fewer.values())}")
    for why, count in fewer.most_common(12):
        print(f"  {count:6}  {why[:120]}")
    print(f"passes directly and not by mvulkan: {len(wrong)}")
    for case in wrong[:60]:
        print(f"  {case}: {by_us[case][0]}, {by_us[case][1][:200]}")
    return 1 if wrong else 0


if __name__ == "__main__":
    sys.exit(main())
