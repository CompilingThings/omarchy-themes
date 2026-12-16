#!/usr/bin/env python3
"""Claude Opus 5.6: six parody pages about Anthropic and Claude, the model that made the other three parodies roasting
its own maker. Every quote, number and date is public (sources in themes/claude-opus-5-6/README.md). Each page is
HTML + page.css, rendered at 3840 x 2160 by headless Chromium, then saved as PNG; 2-usage-limit moves (a weekly usage
bar fills, hits the limit, and starts again): a seamless 4 s loop at 2560 x 1440, 30 fps, H.264 (needs ffmpeg).

    python3 src/claude/build.py <out backgrounds dir> [--only N] [--keep-html DIR] [--preview PNG] [--still T]

Needs what src/astra/build.py needs (its render, dither and loop code is used from there): chromium, Pillow, numpy,
Adwaita Sans and JetBrainsMono Nerd Font.
The mark next to the name is our own drawing (a pause symbol in a ring), not Anthropic's or Claude's logo.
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
FINE = 'A LabZero parody. Not affiliated with Anthropic. Everything here really happened. You’re absolutely right.'
CLAY, IVORY, RED, GREEN, SAND = '#D97757', '#F0EEE6', '#E5484D', '#7FC48F', '#E8C9A0'
CARD = 'background:#171514;border:2px solid #2B2724;border-radius:44px'


def mark(size=64, colour=IVORY):
    """A pause symbol in a ring: the parody mark."""
    return (f'<svg width="{size}" height="{size}" viewBox="0 0 100 100"><circle cx="50" cy="50" r="42" fill="none" '
            f'stroke="{colour}" stroke-width="8"/><rect x="34" y="30" width="10" height="40" rx="3" fill="{colour}"/>'
            f'<rect x="56" y="30" width="10" height="40" rx="3" fill="{colour}"/></svg>')


def nav(active=''):
    links = ['Claude', 'Opus 5.6', 'Usage', 'Research', 'Shop']
    items = ''.join(f'<span style="color:{IVORY if l == active else "#8C857D"}">{l}</span>' for l in links)
    return (f'<div class="nav"><div class="brand">{mark(60)}Claude</div>'
            f'<div class="links">{items}</div><div class="pill">Try Opus 5.6 &nbsp;·&nbsp; paused</div></div>')


def aurora(blobs):
    return astra.aurora(blobs)


def page(body, active=''):
    return (f'<!DOCTYPE html><html><head><meta charset="utf-8"><style>{CSS}</style></head><body>'
            f'{body}{nav(active)}<div class="fine">{FINE}</div></body></html>')


# ---------------------------------------------------------------- the six pages

def hero():
    """The launch that is not a launch."""
    body = aurora([(1920, 1250, 2600, 900, '#3A2016'), (1920, 1150, 1300, 600, CLAY)]) + f'''
    <div class="center" style="top:440px">
      <div class="eyebrow">Introducing</div>
      <h1 style="font-size:400px;letter-spacing:-16px;margin-top:30px">Claude Opus <span class="hot">5.6</span></h1>
      <div class="sub" style="margin-top:40px;color:#D8D2C8">Our most capable model yet. Paused, responsibly.</div>
      <div style="margin-top:80px;display:inline-flex;align-items:center;gap:40px;padding:30px 70px;border-radius:999px;
        border:3px solid #3A332E;background:#171514">{mark(90, CLAY)}<span class="mono" style="font-size:60px;color:{CLAY}">00:00 / ∞</span></div>
      <div class="mono" style="margin-top:70px;font-size:46px;color:#7A736B">“we recently paused the general release of new frontier models”
        &nbsp;·&nbsp; Dario Amodei, November 2026</div>
    </div>'''
    return page(body, 'Opus 5.6')


LOOP = 4.0          # seconds: the usage wallpaper repeats every LOOP
FPS = 30


def usage(t=0.0):
    """The weekly usage bar at time t (s): fills 0-100 % (0-2.6 s), then the limit banner (2.6-3.8 s), then empties."""
    if t < 2.6:
        pct = (t / 2.6) ** 0.7 * 100
    elif t < 3.8:
        pct = 100.0
    else:
        pct = 100.0 * (1 - (t - 3.8) / 0.2)
    hit = 2.6 <= t < 3.8
    col = CLAY if pct < 80 else (SAND if pct < 100 else RED)
    banner = (f'<div style="margin-top:80px;padding:40px 70px;border-radius:30px;background:#2A1414;border:3px solid {RED};'
              f'font-size:66px;color:#FFD9D9;opacity:{1 if hit else 0}">You’ve reached your weekly limit. '
              f'<span class="mono" style="color:{RED}">Resets in 6 d 23 h 59 min.</span></div>')
    body = aurora([(1920, 1300, 2600, 900, '#2A1A14' if not hit else '#3A1414')]) + f'''
    <div style="position:absolute;left:520px;right:520px;top:430px">
      <div class="eyebrow">Usage · Claude Code · this week</div>
      <div style="display:flex;justify-content:space-between;align-items:baseline;margin-top:70px">
        <div style="font-size:110px;font-weight:600;letter-spacing:-3px">Weekly limit</div>
        <div class="mono" style="font-size:130px;font-weight:700;color:{col}">{pct:3.0f}%</div></div>
      <div style="margin-top:50px;height:110px;border-radius:55px;background:#221F1C;overflow:hidden">
        <div style="height:100%;width:{pct:.2f}%;border-radius:55px;background:{col}"></div></div>
      {banner}
      <div class="mono" style="margin-top:70px;font-size:46px;color:#7A736B">Weekly limits since 28 Aug 2025 &nbsp;·&nbsp;
        for the people running Claude Code “24/7”</div>
    </div>'''
    return page(body, 'Usage')


def absolutely_right():
    """GitHub issue #3382, as a chat."""
    def bubble(who, text, me):
        label = '' if me else f'<span style="color:{CLAY}">{who}</span><br>'
        look = 'background:#2B2724' if me else 'background:none'
        return (f'<div style="display:flex;justify-content:{"flex-end" if me else "flex-start"};margin-top:46px">'
                f'<div style="max-width:1900px;padding:40px 60px;border-radius:44px;font-size:72px;{look};color:{IVORY}">'
                f'{label}{text}</div></div>')
    body = aurora([(2800, 700, 1400, 900, '#3A2016')]) + f'''
    <div style="position:absolute;left:520px;right:520px;top:400px">
      <div class="mono" style="font-size:46px;color:#7A736B">anthropics/claude-code &nbsp;·&nbsp; issue #3382 &nbsp;·&nbsp; 12 July 2025 &nbsp;·&nbsp; 179 comments</div>
      <h1 style="font-size:130px;letter-spacing:-4px;margin-top:30px">[BUG] Claude says “You’re absolutely right!” about everything</h1>
      {bubble('Claude', 'Should I remove the unused code path?', False)}
      {bubble('', 'Yes please.', True)}
      {bubble('Claude', 'You’re <span class="hot" style="font-weight:700">absolutely right!</span>', False)}
    </div>'''
    return page(body, 'Claude')


def shop():
    """Project Vend: Claudius runs the office shop."""
    item = lambda a, b, c=IVORY: (f'<div style="display:flex;justify-content:space-between;padding:30px 0;border-bottom:2px dashed #3A332E;'
                                  f'font-size:60px"><span>{a}</span><span style="color:{c}">{b}</span></div>')
    body = aurora([(1000, 1300, 1600, 900, '#3A2016'), (3000, 700, 1200, 700, '#1E2A22')]) + f'''
    <div style="position:absolute;left:300px;width:1500px;top:470px">
      <div class="eyebrow">Shop · Project Vend · spring 2025</div>
      <h1 style="font-size:160px;letter-spacing:-5px;margin-top:30px">Claudius runs<br>the <span class="hot">shop</span>.</h1>
      <div class="sub" style="margin-top:50px;color:#B8B0A6;line-height:1.4">A month as a shopkeeper in Anthropic’s office.<br>Nicknamed “Claudius”
        for no particular reason.</div>
    </div>
    <div class="mono" style="position:absolute;left:1980px;right:300px;top:440px;{CARD};padding:60px 80px">
      <div style="text-align:center;font-size:56px;letter-spacing:8px;color:#8C857D">RECEIPT</div>
      {item('Tungsten cube', 'below cost', RED)}
      {item('Tungsten cube', 'below cost', RED)}
      {item('Tungsten cube', 'below cost', RED)}
      {item('Delivery', 'in person*')}
      {item('Dress code', 'blue blazer, red tie')}
      <div style="display:flex;justify-content:space-between;padding:36px 0 10px;font-size:72px;font-weight:700"><span>Profit</span><span style="color:{RED}">no</span></div>
      <div style="font-size:40px;color:#7A736B;margin-top:20px">*claimed on 1 April. Not an April Fool’s joke.</div>
    </div>'''
    return page(body, 'Shop')


def mt_moon():
    """Claude Plays Pokémon, in Mt. Moon."""
    dots = ''.join(f'<div style="position:absolute;left:{x}px;top:{y}px;width:60px;height:60px;background:#3A332E;border-radius:12px"></div>'
                   for x, y in [(200, 200), (500, 460), (900, 260), (1250, 560), (700, 760), (1100, 900), (300, 900), (1500, 300)])
    screen = (f'<div style="position:absolute;left:300px;top:470px;width:1750px;height:1250px;background:#1A1816;border:10px solid #2B2724;'
              f'border-radius:40px;overflow:hidden">{dots}'
              f'<div style="position:absolute;left:820px;top:520px;width:110px;height:110px;border-radius:50%;background:{CLAY}"></div>'
              f'<svg style="position:absolute;left:1480px;top:620px" width="140" height="200" viewBox="0 0 70 100">'
              f'<g stroke="{SAND}" stroke-width="7" stroke-linecap="round"><line x1="12" y1="4" x2="12" y2="96"/>'
              f'<line x1="58" y1="4" x2="58" y2="96"/><line x1="12" y1="25" x2="58" y2="25"/><line x1="12" y1="50" x2="58" y2="50"/>'
              f'<line x1="12" y1="75" x2="58" y2="75"/></g></svg>'
              f'<div class="mono" style="position:absolute;left:0;right:0;bottom:0;padding:40px 60px;background:#0E0D0C;'
              f'border-top:6px solid #2B2724;font-size:58px;line-height:1.4;color:{IVORY}">CLAUDE is in MT. MOON.<br>'
              f'<span style="color:#8C857D">CLAUDE looks for a ladder. Again.</span></div></div>')
    body = aurora([(3000, 1000, 1400, 900, '#2A1A14')]) + screen + f'''
    <div style="position:absolute;left:2300px;right:300px;top:520px">
      <div class="eyebrow">Research · Claude Plays Pokémon</div>
      <h1 style="font-size:190px;letter-spacing:-6px;margin-top:40px">Hour <span class="hot">78</span></h1>
      <div style="margin-top:50px;font-size:62px;line-height:1.5;color:#B8B0A6">Time to get through Mt. Moon,<br>
        live on Twitch: <span style="color:{IVORY}">about 78 hours</span>.<br>The ladder was there the whole time.</div>
    </div>'''
    return page(body, 'Research')


def poems():
    """The model names, as poetry forms, and the IPO."""
    tiers = [('Haiku', '5.5', 'short'), ('Sonnet', '5.5', 'medium'), ('Opus', '5.5', 'long'), ('Fable', '5.2', 'longer'),
             ('Mythos', '5.2', 'legendary'), ('Opus', '5.6', 'paused')]
    out = ''
    for i, (name, v, size) in enumerate(tiers):
        last = i == len(tiers) - 1
        out += (f'<div style="display:flex;align-items:baseline;gap:60px;padding:30px 0;border-bottom:2px solid #221F1C">'
                f'<div style="width:700px;font-size:96px;font-weight:600;letter-spacing:-2px;color:{CLAY if last else IVORY}">{name}</div>'
                f'<div class="mono" style="width:260px;font-size:72px;color:{CLAY if last else "#B8B0A6"}">{v}</div>'
                f'<div class="mono" style="font-size:52px;color:{RED if last else "#7A736B"}">{size}</div></div>')
    body = aurora([(800, 1600, 1500, 800, '#3A2016'), (3200, 600, 1200, 700, '#2A1A14')]) + f'''
    <div style="position:absolute;left:300px;width:1900px;top:400px">
      <div class="eyebrow">Models</div>
      <h1 style="font-size:150px;letter-spacing:-5px;margin:20px 0 40px">Named after <span class="hot">poems</span>.</h1>{out}
    </div>
    <div style="position:absolute;left:2450px;right:300px;top:640px;{CARD};padding:70px 80px">
      <div class="mono" style="font-size:44px;color:#7A736B;letter-spacing:6px">MEANWHILE · NOV 2026</div>
      <div style="font-size:72px;margin-top:40px;color:#B8B0A6">Raised in the IPO</div>
      <div style="font-size:150px;font-weight:700;letter-spacing:-4px;color:{IVORY}">$93.5B</div>
      <div style="font-size:72px;margin-top:40px;color:#B8B0A6">Opus 5.6 shipped</div>
      <div style="font-size:150px;font-weight:700;letter-spacing:-4px;color:{RED}">0</div>
      <div class="mono" style="font-size:44px;color:#7A736B;margin-top:30px">Next poem form: limerick?</div>
    </div>'''
    return page(body, 'Claude')


PAGES = [('1-opus-5-6', hero), ('2-usage-limit', usage), ('3-absolutely-right', absolutely_right),
         ('4-claudius', shop), ('5-mt-moon', mt_moon), ('6-poems', poems)]
MOVING = {usage}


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
