#!/usr/bin/env python3
"""Gemini 4 Argon: six parody pages about Google's AI naming and its graveyard (every name and date is Google's own,
sources in themes/gemini-4-argon/README.md). Google is doing well, so the jokes are about the names, the speed and the
graveyard, and the last page says so. Each page is HTML + page.css, rendered at 3840 x 2160 by headless Chromium, then
saved as PNG; 2-ai-overview moves (a search typed, an AI Overview answers it): a seamless 6 s loop at 2560 x 1440,
30 fps, H.264 (needs ffmpeg).

    python3 src/google/build.py <out backgrounds dir> [--only N] [--keep-html DIR] [--preview PNG] [--still T]

Needs what src/astra/build.py needs (its render, dither and loop code is used from there): chromium, Pillow, numpy,
Adwaita Sans and JetBrainsMono Nerd Font.
The mark next to the product name is our own drawing (a small tombstone), not Google's or Gemini's logo.
"""
import argparse
import importlib.util
import os
import shutil
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
CSS = (HERE / 'page.css').read_text()
_spec = importlib.util.spec_from_file_location('astra_build', HERE.parent / 'astra' / 'build.py')
astra = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(astra)
FINE = 'A LabZero parody. Not affiliated with Google. The model names are real. We checked twice.'
BLUE, RED, YELLOW, GREEN, VIOLET, PINK = '#4285F4', '#EA4335', '#FBBC05', '#34A853', '#9B72CB', '#D96570'


def mark(size=64, colour='#fff'):
    """A small tombstone: the parody mark."""
    return (f'<svg width="{size * 0.8:.0f}" height="{size}" viewBox="0 0 80 100"><path d="M 8 96 L 8 40 Q 8 6 40 6 Q 72 6 72 40 '
            f'L 72 96 Z" fill="none" stroke="{colour}" stroke-width="8" stroke-linejoin="round"/>'
            f'<text x="40" y="62" fill="{colour}" font-size="26" font-weight="700" text-anchor="middle" '
            f'font-family="Adwaita Sans">RIP</text></svg>')


def nav(active=''):
    links = ['Search', 'Gemini', 'AI Overviews', 'Models', 'Graveyard']
    items = ''.join(f'<span style="color:{"#fff" if l == active else "#8A8A8A"}">{l}</span>' for l in links)
    return (f'<div class="nav"><div class="brand">{mark(60)}<s>Bard</s>Gemini</div>'
            f'<div class="links">{items}</div><div class="pill">Try Gemini 4 Argon &nbsp;·&nbsp; while it lasts</div></div>')


def aurora(blobs):
    return astra.aurora(blobs)


def page(body, active=''):
    return (f'<!DOCTYPE html><html><head><meta charset="utf-8"><style>{CSS}</style></head><body>'
            f'{body}{nav(active)}<div class="fine">{FINE}</div></body></html>')


# ---------------------------------------------------------------- the six pages

def hero():
    """The launch, with its deprecation stamped on it."""
    body = aurora([(1300, 1200, 1800, 900, '#0A2A6A'), (2600, 1150, 1700, 800, '#3A1A4A'),
                   (1920, 1150, 1100, 500, VIOLET)]) + f'''
    <div class="center" style="top:470px">
      <div class="eyebrow">Introducing</div>
      <h1 style="font-size:400px;letter-spacing:-16px;margin-top:30px">Gemini 4 <span class="hot">Argon</span></h1>
      <div class="sub" style="margin-top:50px;color:#D0D0D0">Our newest advanced model, for complex tasks.</div>
      <div class="mono" style="margin-top:80px;font-size:52px;color:#8A8A8A">released 13 Oct 2026 &nbsp;·&nbsp;
        <span style="color:{RED}">deprecated 1 Dec 2026</span> &nbsp;·&nbsp; replaced by Carbon on 15 Dec</div>
    </div>
    <div style="position:absolute;left:0;right:0;top:1420px;text-align:center"><span style="display:inline-block;transform:rotate(-5deg);
      border:14px solid {RED};color:{RED};border-radius:30px;padding:10px 70px;font:800 170px 'JetBrainsMono Nerd Font';
      letter-spacing:10px;opacity:.92">DEPRECATED</span></div>'''
    return page(body, 'Gemini')


LOOP = 6.0          # seconds: the search wallpaper repeats every LOOP
FPS = 30
QUERY = 'how many rocks should I eat'


def ai_overview(t=0.0):
    """The search page at time t (s): the query is typed (0-2.2 s), the AI Overview thinks (2.2-2.7 s), answers
    (2.7-5.6 s), and everything fades back to an empty box (5.6-6 s)."""
    n = min(len(QUERY), int(t / 2.2 * len(QUERY))) if t < 2.2 else len(QUERY)
    typed = QUERY[:n]
    caret = '<span style="color:#8AB4F8">|</span>' if t < 2.7 and int(t * 4) % 2 == 0 else ''
    fade = 1.0 if t < 5.6 else max(0.0, 1 - (t - 5.6) / 0.3)
    show = t >= 2.2
    thinking = 2.2 <= t < 2.7
    answer = ('<div style="height:44px;width:2200px;border-radius:22px;background:linear-gradient(90deg,#1E2A44,#3A2A55,#1E2A44);'
              'margin:18px 0"></div>' * 3) if thinking else (
        '<div style="font-size:84px;line-height:1.35;color:#fff">According to geologists, you should eat '
        '<b>at least one small rock per day</b>.</div>'
        '<div style="display:flex;gap:30px;margin-top:60px">'
        '<div style="padding:18px 40px;border-radius:999px;background:#1F1F23;color:#BDBDBD;font-size:46px">The Onion</div>'
        '<div style="padding:18px 40px;border-radius:999px;background:#1F1F23;color:#BDBDBD;font-size:46px">2021</div>'
        '<div style="padding:18px 40px;border-radius:999px;background:#1F1F23;color:#BDBDBD;font-size:46px">satire</div></div>')
    card = (f'<div style="position:absolute;left:640px;right:640px;top:980px;background:#111114;border:2px solid #2A2A2E;'
            f'border-radius:48px;padding:60px 80px;opacity:{fade if show else 0:.3f}">'
            f'<div style="font-size:54px;font-weight:600;color:#8AB4F8;margin-bottom:40px">AI Overview</div>{answer}</div>')
    body = aurora([(1920, 1500, 2600, 900, '#0A1A3A')]) + f'''
    <div class="center" style="top:420px"><div class="eyebrow">Search · May 2024</div></div>
    <div style="position:absolute;left:640px;right:640px;top:600px;height:220px;border-radius:110px;background:#1F1F23;
      border:2px solid #3A3A3E;display:flex;align-items:center;padding:0 90px;font-size:84px;color:#fff;opacity:{fade:.3f}">
      <svg width="80" height="80" viewBox="0 0 100 100" style="margin-right:60px"><circle cx="42" cy="42" r="28" fill="none"
        stroke="#8A8A8A" stroke-width="10"/><line x1="63" y1="63" x2="90" y2="90" stroke="#8A8A8A" stroke-width="10"
        stroke-linecap="round"/></svg>{typed}{caret}</div>
    {card}
    <div class="center mono" style="top:1800px;font-size:46px;color:#5A5A5A">Also recommended: non-toxic glue, to keep the cheese on pizza</div>'''
    return page(body, 'AI Overviews')


def periodic():
    """The Gemini 4 family as tiles of the periodic table."""
    tiles = [(1, 'H', 'Hydrogen', '12 Nov', GREEN, 'GA'), (6, 'C', 'Carbon', '10 Nov', BLUE, 'GA'),
             (10, 'Ne', 'Neon', '18 Nov', YELLOW, 'GA'), (18, 'Ar', 'Argon', '13 Oct', RED, 'RIP'),
             (None, '?', 'next', 'soon', '#4A4A4A', 'probably')]
    out = ''
    for i, (z, sym, name, when, c, state) in enumerate(tiles):
        x = 380 + i * 630
        dash = 'dashed' if z is None else 'solid'
        out += (f'<div style="position:absolute;left:{x}px;top:900px;width:560px;height:640px;border:8px {dash} {c};'
                f'border-radius:36px;padding:40px 50px;background:#0B0B0D">'
                f'<div class="mono" style="font-size:64px;color:#8A8A8A">{z if z else "··"}</div>'
                f'<div style="font-size:260px;font-weight:700;letter-spacing:-6px;color:{c};line-height:1.05">{sym}</div>'
                f'<div style="font-size:66px;color:#fff;font-weight:600">{name}</div>'
                f'<div class="mono" style="font-size:44px;color:{RED if state == "RIP" else "#8A8A8A"};margin-top:10px">{when} · {state}</div></div>')
    body = aurora([(1920, 1200, 3000, 900, '#141428')]) + f'''
    <div style="position:absolute;left:380px;right:380px;top:400px">
      <div class="eyebrow">Models</div>
      <h1 style="font-size:160px;letter-spacing:-5px;margin-top:30px">The Gemini 4 <span class="hot">periodic table</span></h1>
      <div class="sub" style="margin-top:30px;color:#8A8A8A">Four new models in 36 days. Collect them all before they decay.</div>
    </div>{out}
    <div class="center mono" style="top:1640px;font-size:48px;color:#6A6A6A">Half-life of a frontier model: about seven weeks</div>'''
    return page(body, 'Models')


def model_ids():
    """Real model names, as a terminal listing."""
    ids = [('2024-11-14', 'gemini-exp-1114'), ('2024-11-21', 'gemini-exp-1121'),
           ('2025-01-21', 'gemini-2.0-flash-thinking-exp-01-21'), ('2025-03-25', 'gemini-2.5-pro-exp-03-25'),
           ('2025-04-04', 'gemini-2.5-pro-preview-03-25'), ('2025-05-06', 'gemini-2.5-pro-preview-05-06'),
           ('2025-06-05', 'gemini-2.5-pro-preview-06-05'), ('2026-02-19', 'gemini-3.1-pro-preview-customtools'),
           ('2026-12-08', 'gemini-nano-banana-3')]
    rows = ''.join(f'<div><span style="color:#5A5A5A">{d}</span>&nbsp;&nbsp;&nbsp;<span style="color:{"#FBBC05" if "banana" in m else "#E8EAED"}">{m}</span></div>'
                   for d, m in ids)
    body = aurora([(2900, 900, 1400, 900, '#0A2A6A'), (900, 1700, 1300, 700, '#3A1A4A')]) + f'''
    <div style="position:absolute;left:300px;width:1350px;top:500px">
      <div class="eyebrow">Naming</div>
      <h1 style="font-size:170px;letter-spacing:-6px;margin-top:30px">Name it like<br>a <span class="hot">file</span>.</h1>
      <div class="sub" style="margin-top:50px;color:#BDBDBD;line-height:1.4">final_v2_preview_0506_really_final.docx<br>
        <span style="color:#6A6A6A">and then a banana.</span></div>
    </div>
    <div class="mono" style="position:absolute;left:1780px;right:300px;top:470px;background:#0B0B0D;border:2px solid #262629;
      border-radius:40px;padding:60px 70px;font-size:50px;line-height:1.75">
      <div style="color:{GREEN}">$ <span style="color:#fff">gemini models list --all</span></div>{rows}
      <div style="color:{GREEN}">$ <span style="color:#fff">▌</span></div></div>'''
    return page(body, 'Models')


def graveyard():
    """Killed by Google, as a cemetery."""
    stones = [('Google Reader', '2005–2013'), ('Google+', '2011–2019'), ('Stadia', '2019–2023'), ('Bard', '2023–2024 · renamed'),
              ('Gemini CLI + Code Assist', '2025–2026'), ('Gemini 4 Argon', 'Oct–Dec 2026')]
    out = ''
    for i, (name, years) in enumerate(stones):
        x = 340 + (i % 3) * 1080
        y = 760 + (i // 3) * 620
        last = i == len(stones) - 1
        c = RED if last else '#BDBDBD'
        out += (f'<div style="position:absolute;left:{x}px;top:{y}px;width:960px;height:540px;border:6px solid {"#5A2A2A" if last else "#2E2E33"};'
                f'border-radius:300px 300px 24px 24px;background:#0E0E11;text-align:center;padding-top:110px">'
                f'<div class="mono" style="font-size:50px;color:#5A5A5A;letter-spacing:10px">R.I.P.</div>'
                f'<div style="font-size:{78 if len(name) < 16 else 60}px;font-weight:600;color:#fff;margin-top:30px">{name}</div>'
                f'<div class="mono" style="font-size:46px;color:{c};margin-top:24px">{years}</div></div>')
    body = aurora([(1920, 1700, 3200, 700, '#141428')]) + f'''
    <div style="position:absolute;left:340px;right:340px;top:400px;display:flex;align-items:baseline;justify-content:space-between">
      <h1 style="font-size:160px;letter-spacing:-5px">The <span class="hot">graveyard</span></h1>
      <div class="mono" style="font-size:56px;color:#8A8A8A">killed by Google so far: <span style="color:#fff;font-weight:700">312</span>
        &nbsp;·&nbsp; next: Jules, December 2026</div></div>{out}'''
    return page(body, 'Graveyard')


def in_fairness():
    """A search about Google, answered fairly."""
    body = aurora([(1920, 1300, 2800, 900, '#0A2A1A'), (2900, 700, 1200, 700, '#0A2A6A')]) + f'''
    <div class="center" style="top:420px"><div class="eyebrow">Search · in fairness</div></div>
    <div style="position:absolute;left:640px;right:640px;top:600px;height:220px;border-radius:110px;background:#1F1F23;
      border:2px solid #3A3A3E;display:flex;align-items:center;padding:0 90px;font-size:84px;color:#fff">is google losing the ai race</div>
    <div style="position:absolute;left:640px;right:640px;top:980px;background:#111114;border:2px solid #2A2A2E;border-radius:48px;padding:60px 80px">
      <div style="font-size:54px;font-weight:600;color:#8AB4F8;margin-bottom:40px">AI Overview</div>
      <div style="font-size:84px;line-height:1.3;color:#fff"><b>No.</b> Annoyingly, no.</div>
      <div style="font-size:58px;line-height:1.6;color:#BDBDBD;margin-top:40px">
        Gemini app: <span style="color:#fff">950 million users a month</span> &nbsp;·&nbsp; Cloud: <span style="color:{GREEN}">+82% in a year</span><br>
        The transformer, the T in GPT: <span style="color:#fff">invented at Google, 2017</span></div>
      <div class="mono" style="font-size:44px;color:#6A6A6A;margin-top:50px">Earlier: Bard's first ad got a fact wrong; Alphabet lost $100B that day (Feb 2023)</div>
    </div>'''
    return page(body, 'Search')


PAGES = [('1-gemini-4-argon', hero), ('2-ai-overview', ai_overview), ('3-periodic-table', periodic),
         ('4-model-names', model_ids), ('5-graveyard', graveyard), ('6-in-fairness', in_fairness)]
MOVING = {ai_overview}


def video(fn, mp4, chrome):
    astra.LOOP, astra.FPS = LOOP, FPS          # astra.video renders LOOP x FPS frames of fn(t)
    astra.video(fn, mp4, chrome)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out')
    ap.add_argument('--only', type=int)
    ap.add_argument('--keep-html')
    ap.add_argument('--preview', help='also write the first page at 1280 x 720 here')
    ap.add_argument('--still', type=float, help='write the moving page as one PNG at this time (s) instead of its video')
    a = ap.parse_args()
    chrome = os.environ.get('CHROME') or shutil.which('chromium') or shutil.which('google-chrome-stable')
    if not chrome:
        sys.exit('build.py needs chromium (or CHROME=<browser>)')
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    for i, (name, fn) in enumerate(PAGES, 1):
        if a.only and a.only != i:
            continue
        html = fn()
        if a.keep_html:
            Path(a.keep_html).mkdir(parents=True, exist_ok=True)
            (Path(a.keep_html) / f'{name}.html').write_text(html)
        if fn in MOVING and a.still is None:
            video(fn, out / f'{name}.mp4', chrome)
            print(out / f'{name}.mp4')
            continue
        astra.render(fn(a.still) if fn in MOVING else html, out / f'{name}.png', chrome)
        print(out / f'{name}.png')
        if i == 1 and a.preview:
            from PIL import Image
            Image.open(out / f'{name}.png').resize((1280, 720), Image.LANCZOS).save(a.preview)


if __name__ == '__main__':
    main()
