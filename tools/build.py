"""문서를 검사하고 찾아보기.html을 만든다.

사용법: python tools/build.py            검사하고 찾아보기.html 갱신
        python tools/build.py --check    검사만 하고, 갱신이 빠졌는지 확인
        python tools/build.py --site DIR 배포용 폴더 만들기
"""
import json
import re
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SITE = "https://jungang11.github.io/gamedev-reference/"
REPO = "https://github.com/jungang11/gamedev-reference"
DATE = "2027. 1. 2."
NEW = r"G1[1-3]|F06|S0[78]|E0[1-6]|V1[1-3]|M05|U1[1-4]"  # '신규'로 표시할 ID. 새 묶음을 넣을 때 바꾼다.
LABELS = ["증상", "원리", "요청문", "검증", "근거", "연관"]


def read(path):
    return path.read_text(encoding="utf-8-sig").replace("\r\n", "\n")


def load():
    readme = read(ROOT / "README.md")
    names = list(dict.fromkeys(re.findall(r"\]\(((?:2D|3D|픽셀|공통)/[^/()]+\.md)\)", readme)))
    found = {p.relative_to(ROOT).as_posix() for d in ("2D", "3D", "픽셀", "공통") for p in (ROOT / d).glob("*.md")}
    errors = [f"README 표에 없는 문서: {n}" for n in sorted(found - set(names))]
    errors += [f"README 표에 있지만 없는 문서: {n}" for n in names if n not in found]
    docs = {n: read(ROOT / n) for n in names if n in found}

    ids, related = {}, []
    for name, text in docs.items():
        for block in re.split(r"(?m)^## ", text)[1:]:
            lines = block.strip().split("\n")
            head = re.fullmatch(r"([A-Z]\d\d) · (.+?) \((.+)\)", lines[0])
            if not head:
                errors.append(f"{name}: 제목 형식 오류: {lines[0]}")
                continue
            i = head[1]
            if i in ids:
                errors.append(f"{i}: ID 중복 ({ids[i]}, {name})")
            ids[i] = name
            labels = re.findall(r"(?m)^- \*\*(.+?)\*\* \S", block)
            if labels != LABELS or len(lines) != 8:
                errors.append(f"{i}: 여섯 줄 형식 오류: {labels}")
                continue
            if not re.search(r"\]\(https://[^)\s]+\)", lines[6]):
                errors.append(f"{i}: 근거 링크 없음")
            related += [(i, r) for r in re.findall(r"\[([A-Z]\d\d)\]", lines[7])]
    errors += [f"{a}: 없는 연관 항목 {b}" for a, b in related if b not in ids]
    count = re.search(r"(\d+)개 문서 · (\d+)개 항목", readme)
    if not count or (int(count[1]), int(count[2])) != (len(docs), len(ids)):
        errors.append(f"README 개수를 '{len(docs)}개 문서 · {len(ids)}개 항목'으로 고치세요.")
    return docs, ids, errors


def render(docs, ids):
    data = json.dumps(docs, ensure_ascii=False, separators=(",", ":")).replace("<", "\\u003c")
    new = json.dumps([i for i in ids if re.fullmatch(NEW, i)])
    html = read(ROOT / "tools" / "template.html")
    for key, value in {"__SITE__": SITE, "__REPO__": REPO, "__DATE__": DATE, "__NEW__": new, "__DATA__": data}.items():
        html = html.replace(key, value)
    return html


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    docs, ids, errors = load()
    readme = read(ROOT / "README.md")
    errors += [f"README에 없는 AI용 메모: {p.name}" for p in (ROOT / "AI").glob("*.md") if f"(AI/{p.name})" not in readme]
    if errors:
        print("\n".join(errors))
        return 1
    html, page = render(docs, ids), ROOT / "찾아보기.html"
    if "--check" in sys.argv:
        if not page.exists() or read(page) != html:
            print("찾아보기.html이 오래됐습니다. python tools/build.py를 실행하세요.")
            return 1
    elif "--site" in sys.argv:
        out = Path(sys.argv[sys.argv.index("--site") + 1])
        out.mkdir(parents=True, exist_ok=True)
        for name in ("index.html", "찾아보기.html"):
            (out / name).write_text(html, encoding="utf-8", newline="\n")
        shutil.copytree(ROOT / "AI", out / "AI", dirs_exist_ok=True)
    else:
        page.write_text(html, encoding="utf-8", newline="\n")
    print(f"통과: {len(docs)}개 문서, {len(ids)}개 항목")
    return 0


if __name__ == "__main__":
    sys.exit(main())
