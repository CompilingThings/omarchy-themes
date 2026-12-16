#!/usr/bin/env python3
"""Personal Superintelligence: six parody pages about Meta's AI years (every number a public statement or a reported
figure, sources in themes/personal-superintelligence/README.md). Each page is HTML + page.css, rendered at 3840 x 2160
by headless Chromium, then saved as PNG; 2-reality-labs moves (what Reality Labs loses each second, counted live, at
the 2025 rate): a seamless 4 s loop at 2560 x 1440, 30 fps, H.264 (needs ffmpeg).

    python3 src/meta/build.py <out backgrounds dir> [--only N] [--keep-html DIR] [--preview PNG]

Needs what src/astra/build.py needs (its render, dither and loop code is used from there): chromium, Pillow, numpy,
Adwaita Sans and JetBrainsMono Nerd Font.
The mark next to the company name is our own drawing (a VR headset), not Meta's logo.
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
FINE = 'A LabZero parody. Not affiliated with Meta. The numbers are real. The legs were motion capture.'
BLUE, VIOLET, RED, GREEN, AMBER = '#2D7FF9', '#A855F7', '#FF4D5E', '#3DDC97', '#FFB020'
PER_SECOND = 19.19e9 / (365 * 24 * 3600)      # Reality Labs' 2025 operating loss, spread over every second: ~$608


def mark(size=64, colour='#fff'):
    """A VR headset seen from the front: the parody mark."""
    return (f'<svg width="{size * 1.6:.0f}" height="{size}" viewBox="0 0 160 100"><rect x="6" y="18" width="148" height="64" '
            f'rx="30" fill="none" stroke="{colour}" stroke-width="9"/><circle cx="52" cy="50" r="15" fill="{colour}"/>'
            f'<circle cx="108" cy="50" r="15" fill="{colour}"/></svg>')


def nav(active=''):
    links = ['Muse', '<s>Llama</s>', '<s>Metaverse</s>', 'Open source', 'Careers']
    items = ''.join(f'<span style="color:{"#fff" if l == active else "#8A8A8A"}">{l}</span>' for l in links)
    return (f'<div class="nav"><div class="brand">{mark(56)}<s>Facebook</s>Meta</div>'
            f'<div class="links">{items}</div><div class="pill">Now with legs</div></div>')


def aurora(blobs):
    return astra.aurora(blobs)


def page(body, active=''):
    return (f'<!DOCTYPE html><html><head><meta charset="utf-8"><style>{CSS}</style></head><body>'
            f'{body}{nav(active)}<div class="fine">{FINE}</div></body></html>')


# ---------------------------------------------------------------- the six pages

def hero():
    """The pitch, with its footnotes."""
    body = aurora([(1500, 1250, 2200, 900, '#0A2A6A'), (2500, 1150, 1500, 700, '#4A1A7A'),
                   (1920, 1150, 1100, 500, BLUE)]) + f'''
    <div class="center" style="top:450px">
      <div class="eyebrow">Meta Superintelligence Labs</div>
      <h1 style="font-size:290px;letter-spacing:-12px;margin-top:40px">Personal <span class="hot">superintelligence</span>.</h1>
      <h1 style="font-size:290px;letter-spacing:-12px;margin-top:10px">For everyone.<span style="color:{BLUE}">*</span></h1>
      <div class="sub" style="margin-top:80px;color:#BDBDBD">From the people who brought you the metaverse.</div>
      <div class="mono" style="margin-top:60px;font-size:46px;color:#6A6A6A"><span style="color:{BLUE}">*</span>
        the best model: paid subscribers only &nbsp;·&nbsp; powered by a data center the size of most of Manhattan</div>
    </div>'''
    return page(body, 'Muse')


LOOP = 4.0          # seconds: the counter wallpaper repeats every LOOP (it starts again at $0 every second)
FPS = 30


def reality_labs(t=0.0):
    """The counter at time t (s): dollars lost so far this second, back to $0 on the next second."""
    frac = t % 1.0
    lost = int(PER_SECOND * frac)
    pulse = 0.55 + 0.45 * (1 - frac)                                   # the red glow flashes as each second starts
    glow = (f'<div style="position:absolute;left:{1920 - 1250}px;top:{1180 - 450}px;width:2500px;height:900px;'
            f'border-radius:50%;background:#7A0A20;filter:blur(240px);opacity:{pulse:.3f}"></div>')
    body = glow + f'''
    <div class="center" style="top:430px">
      <div class="eyebrow">Reality Labs · live</div>
      <div class="sub" style="margin-top:60px;font-size:80px;color:#D0D0D0">Lost on the metaverse this second</div>
      <div class="mono" style="margin-top:30px;font-size:400px;font-weight:700;letter-spacing:-14px;color:#fff">${lost:,}</div>
      <div class="mono" style="margin-top:30px;font-size:60px;color:{RED}">…and again next second</div>
    </div>
    <div class="center" style="top:1530px;display:flex;justify-content:center;gap:140px;font-size:56px;color:#8A8A8A">
      <div>Lost since 2020: <span style="color:#fff;font-weight:600">more than $88 billion</span></div>
      <div>Horizon Worlds: <span style="color:#fff;font-weight:600">moved to phones</span></div>
      <div>Legs: <span style="color:{GREEN};font-weight:600">shipped</span></div></div>'''
    return page(body, '<s>Metaverse</s>')


def open_closed():
    """The open-source position, by date."""
    rows = [('JUL 2024', 'letter', '“Open Source AI Is the Path Forward”', 'OPEN', GREEN),
            ('JUL 2025', 'earnings', 'won’t open source all superintelligence models', 'CLOSING', AMBER),
            ('APR 2026', 'launch', 'Muse Spark replaces Llama. Weights: no', 'CLOSED', RED),
            ('AUG 2026', 'essay', 'Muse Glimmer + 6,500 words on American open source', 'OPEN', GREEN),
            ('OCT 2026', 'launch', 'Muse Wonder Full: subscribers only', 'CLOSED', RED)]
    items = ''
    for when, what, said, state, c in rows:
        items += (f'<div style="display:flex;align-items:center;gap:60px;padding:40px 0;border-bottom:2px solid #1A1A1A">'
                  f'<div class="mono" style="width:330px;font-size:50px;color:#8A8A8A">{when}</div>'
                  f'<div class="mono" style="width:300px;font-size:46px;color:#5A5A5A">{what}</div>'
                  f'<div style="flex:1;font-size:66px;color:#fff">{said}</div>'
                  f'<div class="mono" style="width:340px;text-align:right;font-size:56px;font-weight:700;color:{c}">{state}</div></div>')
    body = aurora([(700, 1700, 1500, 800, '#0A2050'), (3300, 500, 1100, 700, '#3A1460')]) + f'''
    <div style="position:absolute;left:300px;right:300px;top:390px">
      <div class="eyebrow">Open source</div>
      <h1 style="font-size:160px;letter-spacing:-5px;margin:20px 0 60px">Open. Closed. <span class="hot">Open-ish.</span></h1>{items}
      <div class="mono" style="margin-top:60px;font-size:52px;color:#BDBDBD">Current position: depends which model you ask about
        &nbsp;·&nbsp; Llama: <span style="color:{RED}">retired</span></div></div>'''
    return page(body, 'Open source')


def leaderboard():
    """Llama 4 Maverick: the arena version and the download."""
    def bar(x, rank, name, note, c, solid):
        h = 1000 * (33 - rank) / 32                                     # rank 1 = full height
        style = f'background:{c}' if solid else f'border:6px dashed {c}'
        return (f'<div style="position:absolute;left:{x}px;bottom:{2160 - 1720}px;width:560px;height:{h:.0f}px;{style};border-radius:24px 24px 0 0"></div>'
                f'<div style="position:absolute;left:{x}px;width:560px;top:{1720 - h - 190:.0f}px;text-align:center;font-size:150px;font-weight:700;color:#fff">#{rank}</div>'
                f'<div style="position:absolute;left:{x - 100}px;width:760px;top:1760px;text-align:center;font-size:54px;color:#fff;font-weight:600">{name}</div>'
                f'<div style="position:absolute;left:{x - 100}px;width:760px;top:1840px;text-align:center;font-size:42px;color:#8A8A8A">{note}</div>')
    body = aurora([(2400, 900, 1400, 900, '#0A2A6A')]) + f'''
    <div style="position:absolute;left:300px;width:1500px;top:470px">
      <div class="eyebrow">Benchmarks</div>
      <h1 style="font-size:150px;letter-spacing:-5px;margin-top:30px">Llama 4 Maverick:<br>#2 on LMArena.<span style="color:{BLUE}">*</span></h1>
      <div class="sub" style="margin-top:60px;font-size:60px;color:#BDBDBD;line-height:1.35"><span style="color:{BLUE}">*</span> a different,
        “experimental” chat-tuned version.<br>The one you could download: #32.</div>
      <div class="mono" style="margin-top:60px;font-size:44px;color:#6A6A6A">April 2025 · LMArena: “did not match what we expect”</div>
    </div>''' + bar(2000, 2, 'the arena version', 'not released', BLUE, True) + bar(2780, 32, 'the released version', 'Llama-4-Maverick-17B-128E', '#5A5A5A', False)
    return page(body, '<s>Llama</s>')


def careers():
    """A job post at Meta Superintelligence Labs."""
    perk = lambda a, b, c='#fff': (f'<div style="display:flex;justify-content:space-between;align-items:baseline;padding:34px 0;'
                                   f'border-bottom:2px solid #1F1F1F;font-size:60px"><span style="color:#8A8A8A">{a}</span>'
                                   f'<span style="color:{c};font-weight:600">{b}</span></div>')
    body = aurora([(800, 600, 1400, 900, '#0A2050'), (3200, 1600, 1300, 800, '#3A1460')]) + f'''
    <div style="position:absolute;left:300px;width:1450px;top:480px">
      <div class="eyebrow">Careers · we’re hiring</div>
      <h1 style="font-size:160px;letter-spacing:-5px;margin-top:30px">Research scientist, <span class="hot">superintelligence</span></h1>
      <div class="sub" style="margin-top:50px;color:#BDBDBD">Menlo Park · full time · no experience in the metaverse needed</div>
      <div style="display:inline-block;margin-top:80px;padding:34px 80px;border-radius:999px;background:#fff;color:#000;font-size:60px;font-weight:600">Apply</div>
      <span style="margin-left:50px;font-size:52px;color:#6A6A6A">or wait for the offer</span>
    </div>
    <div style="position:absolute;left:1950px;right:300px;top:470px;background:#0B0B0D;border:2px solid #262629;border-radius:48px;padding:50px 80px">
      <div class="mono" style="font-size:44px;color:#6A6A6A;letter-spacing:6px">THE PACKAGE (REPORTED)</div>
      {perk('Pay', 'up to $300M / 4 years')}
      {perk('Offers to one startup’s team', 'up to $1B+')}
      {perk('…accepted by', 'nobody', RED)}
      {perk('Shortest stay', 'under a month')}
      {perk('Chief AI scientist', 'left, Nov 2025', AMBER)}
      {perk('Free lunch', 'yes', GREEN)}
    </div>'''
    return page(body, 'Careers')


def live_demo():
    """Connect 2025: the glasses demo."""
    wifi = ''.join(f'<path d="M {960 - r} {1150 - r * 0.15} Q 960 {1150 - r * 1.25} {960 + r} {1150 - r * 0.15}" fill="none" '
                   f'stroke="{"#fff" if i == 0 else "#3A3A3A"}" stroke-width="44" stroke-linecap="round"/>'
                   for i, r in enumerate((130, 270, 410)))
    body = aurora([(960, 1100, 1300, 900, '#0A2A6A'), (3000, 1200, 1500, 900, '#3A1460')]) + f'''
    <svg style="position:absolute;left:0;top:0" width="1920" height="2160">{wifi}
      <circle cx="960" cy="1150" r="46" fill="#fff"/>
      <text x="960" y="1420" fill="#fff" font-size="110" font-weight="600" text-anchor="middle" font-family="Adwaita Sans">Connecting…</text>
      <text x="960" y="1520" fill="#6A6A6A" font-size="54" text-anchor="middle" font-family="JetBrainsMono Nerd Font">Live AI · cooking demo · try 2</text></svg>
    <div style="position:absolute;left:1950px;right:300px;top:520px">
      <div class="eyebrow">Live demo · Connect 2025</div>
      <h1 style="font-size:170px;letter-spacing:-6px;margin-top:30px">“Hey Meta,<br>start <span class="hot">Live AI</span>.”</h1>
      <div style="margin-top:80px;font-size:58px;line-height:1.5;color:#BDBDBD">Blamed on stage: <span style="color:#fff">the Wi-Fi</span><br>
        Real cause: <span style="color:#fff">it woke every pair of glasses in the room</span><br>
        Meta’s CTO: <span style="color:{RED}">“we DDoS’d ourselves”</span></div>
      <div class="mono" style="margin-top:70px;font-size:46px;color:#6A6A6A">Earlier: avatar legs, Connect 2022 (motion capture)</div>
    </div>'''
    return page(body)


PAGES = [('1-personal-superintelligence', hero), ('2-reality-labs', reality_labs), ('3-open-closed', open_closed),
         ('4-leaderboard', leaderboard), ('5-careers', careers), ('6-live-demo', live_demo)]
MOVING = {reality_labs}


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
