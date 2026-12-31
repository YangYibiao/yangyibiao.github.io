#!/usr/bin/env python3
"""Generate Featured Publications HTML from paper.json into index.html and pub.html.

Single-source workflow:
  1. Edit paper.json (set "featured": true, "featured_order", "topic", "doi", "meta", "contribution").
  2. Run `python3 generate_papers.py` to update both index.html and pub.html in-place.
"""

from __future__ import annotations

import html
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent
PAPER_JSON = ROOT / "paper.json"
TARGETS = [ROOT / "index.html", ROOT / "pub.html"]

START_MARKER = "<!-- FEATURED_PUBLICATIONS_START -->"
END_MARKER = "<!-- FEATURED_PUBLICATIONS_END -->"


def make_bibtex_key(entry: dict) -> str:
    first_author = entry["author"][0].replace("*", "").strip()
    surname = re.sub(r"[^a-zA-Z]", "", first_author.split()[-1]).lower() or "yang"
    year = str(entry.get("year") or "").strip()
    tier = (entry.get("tier") or "").split(",")[0].strip()
    venue = re.sub(r"[^a-zA-Z]", "", tier).lower() or "paper"
    title_words = re.findall(r"[a-zA-Z0-9]+", entry["title"])
    keyword = title_words[0].lower() if title_words else "work"
    return f"{surname}{year}{venue}_{keyword}"


def build_bibtex(entry: dict) -> str:
    is_journal = (
        not entry.get("conference", True)
        or "Proceedings of the ACM on" in entry.get("publisher", "")
        or "Transactions" in entry.get("publisher", "")
    )
    entry_type = "article" if is_journal else "inproceedings"
    key = make_bibtex_key(entry)
    authors = " and ".join(a.replace("*", "").strip() for a in entry["author"])
    title = entry["title"]
    venue = entry.get("publisher", "")
    year = str(entry.get("year", ""))

    lines = [f"@{entry_type}{{{key},"]
    lines.append(f"  author    = {{{authors}}},")
    lines.append(f"  title     = {{{{{title}}}}},")
    if is_journal:
        lines.append(f"  journal   = {{{venue}}},")
    else:
        lines.append(f"  booktitle = {{{venue}}},")
    if entry.get("volume"):
        lines.append(f"  volume    = {{{entry['volume']}}},")
    if entry.get("page"):
        lines.append(f"  pages     = {{{entry['page']}}},")
    lines.append(f"  year      = {{{year}}},")
    doi_url = entry.get("doi") or ""
    doi_match = re.search(r"(10\.\d{4,9}/[^\s]+)", doi_url)
    if doi_match:
        lines.append(f"  doi       = {{{doi_match.group(1)}}},")
    elif doi_url:
        lines.append(f"  url       = {{{doi_url}}},")
    lines[-1] = lines[-1].rstrip(",")
    lines.append("}")
    return "\n".join(lines)


def format_authors(entry: dict) -> str:
    corr = entry.get("corresponding")
    equal = bool(entry.get("equal"))
    formatted = []
    for idx, raw_author in enumerate(entry["author"]):
        bare = raw_author.replace("*", "").strip()
        is_yang = bare in ("Yibiao Yang", "杨已彪")
        if corr is True:
            is_corr = is_yang
        elif isinstance(corr, list):
            is_corr = bare in corr
        else:
            is_corr = raw_author.endswith("*")

        name = html.escape(bare)
        if is_corr:
            name += "*"
        if is_yang:
            name = f"<b>{name}</b>"
        if equal and idx < 2:
            name += "†"
        formatted.append(name)
    return ", ".join(formatted)


def render_featured_card(entry: dict) -> str:
    title = html.escape(entry["title"])
    doi_url = (entry.get("doi") or "").strip()
    url = (entry.get("url") or "").strip()
    pdf_path = url if url.endswith(".pdf") else ""
    primary_link = doi_url or url

    topic = (entry.get("topic") or "").strip()
    topic_html = (
        f'<span class="pub-topic">{html.escape(topic)}</span>' if topic else ""
    )

    if primary_link:
        title_html = (
            f'<a href="{html.escape(primary_link)}" class="paper-title" '
            f'target="_blank" rel="noopener noreferrer">{title}</a>'
        )
    else:
        title_html = f'<span class="paper-title">{title}</span>'

    authors_html = format_authors(entry)
    publisher = html.escape(entry.get("publisher", ""))
    year = html.escape(str(entry.get("year", "")))
    tier = (entry.get("tier") or "").strip()
    award = (entry.get("award") or "").strip()

    tier_cls = "venue-ccf-a" if "CCF-A" in tier else ""
    tier_html = f' (<span class="{tier_cls}">{html.escape(tier)}</span>)' if tier else ""
    award_html = (
        f' <span class="venue-award">🏆 {html.escape(award)}</span>' if award else ""
    )

    actions: list[str] = []
    if pdf_path and (ROOT / pdf_path).exists():
        actions.append(
            f'<a href="{html.escape(pdf_path)}" class="pub-btn pub-btn-pdf" '
            f'target="_blank" rel="noopener noreferrer"><i class="far fa-file-pdf"></i> PDF</a>'
        )
    if doi_url:
        actions.append(
            f'<a href="{html.escape(doi_url)}" class="pub-btn" '
            f'target="_blank" rel="noopener noreferrer"><i class="fas fa-external-link-alt"></i> DOI</a>'
        )
    for label, link in (entry.get("meta") or {}).items():
        if not link:
            continue
        icon = "fab fa-github" if "github.com" in link else "fas fa-box-open"
        actions.append(
            f'<a href="{html.escape(link)}" class="pub-btn" '
            f'target="_blank" rel="noopener noreferrer"><i class="{icon}"></i> {html.escape(label)}</a>'
        )
    if entry.get("defects"):
        defects_label = entry.get("defects_label") or "Defect list"
        actions.append(
            f'<a href="{html.escape(entry["defects"])}" class="pub-btn pub-btn-defects">'
            f'<i class="fas fa-bug"></i> {html.escape(defects_label)}</a>'
        )

    bibtex = html.escape(build_bibtex(entry), quote=True)
    actions.append(
        f'<button type="button" class="pub-btn bibtex-btn" data-bibtex="{bibtex}">'
        f'<i class="fas fa-quote-right"></i> BibTeX</button>'
    )

    actions_html = f'<div class="pub-actions">{"".join(actions)}</div>'

    contrib = (entry.get("contribution") or "").strip()
    contrib_html = ""
    if contrib:
        contrib_html = (
            '\n      <details class="contribution-details">'
            "\n        <summary>Contribution</summary>"
            f'\n        <div class="featured-contribution">{html.escape(contrib)}</div>'
            "\n      </details>"
        )

    return (
        '    <li class="publication-card highlight">'
        '\n      <div class="pub-header">'
        f"\n        {title_html}"
        f"{(' ' + topic_html) if topic_html else ''}"
        "\n      </div>"
        f'\n      <div class="pub-authors">{authors_html}</div>'
        f'\n      <div class="pub-venue"><em>{publisher}, {year}{tier_html}{award_html}</em></div>'
        f"\n      {actions_html}"
        f"{contrib_html}"
        "\n    </li>"
    )


def render_featured_list(papers: list[dict]) -> str:
    featured = [p for p in papers if p.get("featured")]
    featured.sort(
        key=lambda p: (
            p.get("featured_order", 9999),
            -(int(p.get("year") or 0)),
        )
    )
    items = "\n".join(render_featured_card(p) for p in featured)
    return f'<ul class="publications-list">\n{items}\n  </ul>'


def inject_block(path: Path, rendered: str) -> bool:
    content = path.read_text(encoding="utf-8")
    pattern = re.compile(
        re.escape(START_MARKER) + r".*?" + re.escape(END_MARKER),
        flags=re.DOTALL,
    )
    if not pattern.search(content):
        raise RuntimeError(f"Markers not found in {path}")
    replacement = f"{START_MARKER}\n  {rendered}\n  {END_MARKER}"
    updated = pattern.sub(lambda _: replacement, content, count=1)
    if updated != content:
        path.write_text(updated, encoding="utf-8")
        return True
    return False


def main() -> None:
    papers = json.loads(PAPER_JSON.read_text(encoding="utf-8"))
    rendered = render_featured_list(papers)
    for target in TARGETS:
        changed = inject_block(target, rendered)
        status = "updated" if changed else "up-to-date"
        print(f"{target.name}: {status}")


if __name__ == "__main__":
    main()
