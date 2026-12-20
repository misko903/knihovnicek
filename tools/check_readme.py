"""Checks that the tables of libraries in the three READMEs agree with assets/kniznice.json and with each other.

Usage: python tools/check_readme.py [folder of the project]   (runs in CI)

Names may differ from the list (the READMEs use the full ones), but must be the same in all READMEs.
"""
import json
import os
import re
import sys

READMES = ("README.md", "README.cs.md", "README.en.md")
SYSTEMS = {"tritius": "Tritius", "dawinci": "DaWinci", "arl": "ARL", "vufind": "Koha"}  # portal is translated
MARKS = "✅⬇🔍🌐❔"
ROW = re.compile(r'<tr><td(?: align="center")?>.*?</td><td>(.*?)</td><td>(.*?)</td><td><code>(.*?)</code></td>'
                 r'<td align="center">(.*?)</td></tr>')
REGION = re.compile(r'<tr><td colspan="5".*?><b>(.*?)</b></td></tr>')
OTHER = re.compile(r"\| (.+?) \| `(https://.+?)` \|")  # the catalogues without e-books


def read_readme(text):
    """The libraries of both countries [(country, region, url, name, system, mark)], the other catalogues, errors."""
    libraries, others, errors = [], [], []
    country = -1
    region = None
    inside = False
    for number, line in enumerate(text.splitlines(), 1):
        if line == "<table>":
            country += 1
            region = None
            inside = True
        elif line == "</table>":
            inside = False
        elif inside and REGION.fullmatch(line):
            region = REGION.fullmatch(line).group(1)
        elif inside and ROW.fullmatch(line):
            name, system, url, tested = ROW.fullmatch(line).groups()
            mark = "".join(c for c in tested if c in MARKS)
            libraries.append((country, region, url, name, system, mark))
            link = re.search(r'href="(.*?)"', tested)
            if link and link.group(1) != url:
                errors.append("%s: the link on the right goes to %s" % (url, link.group(1)))
        elif inside and line != "<tr></tr>" and "<th>" not in line:
            errors.append("line %d: a row the check does not understand" % number)
        elif OTHER.fullmatch(line):
            others.append(OTHER.fullmatch(line).groups())
    if country != 1:
        errors.append("expected 2 tables of libraries, found %d" % (country + 1))
    return libraries, others, errors


def read_list(data):
    """{url: (country, region, system, webOnly)} in the order of the list."""
    return {l["url"]: (country, group["region"], l["system"], l.get("webOnly", False))
            for country, key in enumerate(("slovak", "czech")) for group in data[key] for l in group["libraries"]}


def compare(known, libraries, others):
    errors = []
    urls = [l[2] for l in libraries]
    for url in sorted({u for u in urls if urls.count(u) > 1}):
        errors.append("%s: twice in the tables" % url)
    errors += ["%s: missing in the tables" % u for u in known if u not in urls]
    errors += ["%s: not in kniznice.json" % u for u in urls if u not in known]
    errors += ["%s: in kniznice.json, but also among the catalogues without e-books" % u for _, u in others if u in known]
    for country, region, url, _, system, mark in libraries:
        if url not in known:
            continue
        k_country, k_region, k_system, web_only = known[url]
        if country != k_country:
            errors.append("%s: in the table of the other country" % url)
        elif k_region and region != k_region:  # the portal has no region in the list
            errors.append("%s: region %s, in kniznice.json %s" % (url, region, k_region))
        if system != SYSTEMS.get(k_system, system):
            errors.append("%s: system %s, in kniznice.json %s" % (url, system, k_system))
        wanted = "⬇" if web_only else "🌐" if k_system in ("arl", "portal") else None
        if wanted and mark != wanted:
            errors.append("%s: marked %s, should be %s" % (url, mark or "with nothing", wanted))
        elif not wanted and mark in ("⬇", "🌐"):
            errors.append("%s: marked %s, but the application can borrow there" % (url, mark))
    return errors


def same(first, libraries, others):
    """What differs from the first README; the words are translated, the portal's system and name too."""
    errors = []
    a = {l[2]: l for l in first[0]}
    for country, region, url, name, system, mark in libraries:
        if url not in a:
            continue  # reported by compare
        _, _, _, a_name, a_system, a_mark = a[url]
        if name != a_name and "Knihovny.cz" not in name:
            errors.append("%s: name %s, in %s %s" % (url, name, READMES[0], a_name))
        if mark != a_mark:
            errors.append("%s: marked %s, in %s %s" % (url, mark or "with nothing", READMES[0], a_mark or "nothing"))
    if not errors and [l[2] for l in libraries] != [l[2] for l in first[0]]:
        errors.append("the libraries are not in the same order as in " + READMES[0])
    if others != first[1]:
        for name, url in sorted(set(others) ^ set(first[1])):
            errors.append("%s (%s): catalogue without e-books, not the same in %s" % (url, name, READMES[0]))
        if set(others) == set(first[1]):
            errors.append("the catalogues without e-books are not in the same order as in " + READMES[0])
    return errors


def check(root):
    with open(os.path.join(root, "assets", "kniznice.json"), encoding="utf-8") as f:
        known = read_list(json.load(f))
    result = []
    first = None
    for name in READMES:
        with open(os.path.join(root, name), encoding="utf-8") as f:
            libraries, others, errors = read_readme(f.read())
        errors += compare(known, libraries, others)
        if first is None:
            first = (libraries, others)
        else:
            errors += same(first, libraries, others)
        result += ["%s: %s" % (name, e) for e in errors]
    return len(known), result


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    count, problems = check(sys.argv[1] if len(sys.argv) > 1 else os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
    for p in problems:
        print(p)
    print("%d libraries, %d differences" % (count, len(problems)))
    sys.exit(1 if problems else 0)
