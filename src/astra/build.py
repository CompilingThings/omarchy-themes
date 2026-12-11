#!/usr/bin/env python3
"""Astra 6.3: six parody "launch page" wallpapers about OpenAI's GPT-6.3 Astra, the model that was everywhere in
December 2026 except released (leaks, "testers say", no announcement). Each page is HTML + page.css, rendered at
3840 x 2160 by headless Chromium, then saved as PNG; 3-thinking moves (dot, ripples, typing dots): a seamless
2.4 s loop at 2560 x 1440, 30 fps, H.264 (needs ffmpeg).

    python3 src/astra/build.py <out backgrounds dir> [--only N] [--keep-html DIR]

Needs: chromium (or CHROME=<browser>), Pillow and numpy (PYTHON=... in src/build), the Adwaita Sans font (Omarchy ships it) and JetBrainsMono Nerd Font.
The mark next to "OpenAI" is our own drawing (a six-arm loading spinner), not OpenAI's logo.
"""
import argparse
import math
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
CSS = (HERE / 'page.css').read_text()
FINE = 'A LabZero parody. Not affiliated with OpenAI. No models were released in the making of this wallpaper.'


def spinner(size=64, colour='#fff'):
    """Six rounded arms round a centre, fading like a loading spinner: the parody mark."""
    arms = []
    for i in range(6):
        op = 0.25 + 0.75 * (i / 5)
        arms.append(f'<rect x="44" y="6" width="12" height="34" rx="6" fill="{colour}" opacity="{op:.2f}" '
                    f'transform="rotate({i * 60} 50 50)"/>')
    return f'<svg width="{size}" height="{size}" viewBox="0 0 100 100">{"".join(arms)}</svg>'


def nav(active=''):
    links = ['Research', 'Products', 'Benchmarks', 'Vibes', 'Safety (soon)']
    items = ''.join(f'<span style="color:{"#fff" if l == active else "#A1A1AA"}">{l}</span>' for l in links)
    return (f'<div class="nav"><div class="brand">{spinner(70)}OpenAI</div><div class="links">{items}</div>'
            f'<div class="pill">Try Astra &nbsp;·&nbsp; coming soon</div></div>')


def aurora(blobs):
    """blobs: (x, y, w, h, colour) in px."""
    return '<div class="aurora">' + ''.join(
        f'<div class="blob" style="left:{x - w / 2}px;top:{y - h / 2}px;width:{w}px;height:{h}px;background:{c}"></div>'
        for x, y, w, h, c in blobs) + '</div>'


def page(body, active=''):
    return (f'<!DOCTYPE html><html><head><meta charset="utf-8"><style>{CSS}</style></head><body>'
            f'{body}{nav(active)}<div class="fine">{FINE}</div></body></html>')


# ---------------------------------------------------------------- the six pages

def coming_soon():
    unit = lambda n, l: (f'<div style="width:330px"><div style="font:600 200px \'JetBrainsMono Nerd Font\';'
                         f'letter-spacing:-6px">{n}</div><div class="eyebrow" style="font-size:40px;letter-spacing:6px">'
                         f'{l}</div></div>')
    colon = '<div style="font:300 160px \'Adwaita Sans\';color:#3F3F46;margin-top:6px">:</div>'
    count = colon.join(unit('00', l) for l in ('DAYS', 'HOURS', 'MINUTES', 'SECONDS'))
    body = aurora([(1920, 900, 2400, 900, '#3B5BDB'), (1500, 1000, 1200, 700, '#9C6BFF'),
                   (2400, 1000, 1200, 700, '#FF6FB5'), (1920, 1200, 1600, 500, '#FF9F5A')]) + f'''
    <div class="center" style="top:470px">
      <div class="eyebrow">Introducing</div>
      <h1 style="font-size:330px;margin-top:30px">GPT-6.3 <span class="grad">Astra</span></h1>
      <div class="sub" style="margin-top:40px">Our most capable model ever. Again. Allegedly.</div>
      <div style="display:flex;justify-content:center;gap:40px;margin-top:110px">{count}</div>
      <div class="sub" style="margin-top:70px;font-size:54px;color:#A1A1AA">Launching soon™ &nbsp;·&nbsp; any day now
        &nbsp;·&nbsp; probably &nbsp;·&nbsp; ok, 2027</div>
      <div style="display:flex;justify-content:center;gap:40px;margin-top:90px;font-size:50px;font-weight:500">
        <div style="background:#fff;color:#000;border-radius:999px;padding:34px 70px">Join the waitlist</div>
        <div style="border:2px solid #52525B;border-radius:999px;padding:34px 70px">Read the leak ›</div>
      </div>
    </div>'''
    return page(body)


def benchmarks():
    bars = [('Last year\'s hype', 61, '#3F3F46'), ('Everyone else', 74, '#52525B'), ('GPT-6.2 Astra', 71, '#71717A')]
    base, h100, x0, bw, gap = 1700, 900, 1830, 300, 120
    svg = []
    for i, (name, v, c) in enumerate(bars):
        x = x0 + i * (bw + gap)
        h = h100 * v / 100
        svg.append(f'<rect x="{x}" y="{base - h}" width="{bw}" height="{h}" rx="18" fill="{c}"/>'
                   f'<text x="{x + bw / 2}" y="{base - h - 40}" fill="#D4D4D8" font-size="64" font-weight="600" '
                   f'text-anchor="middle">{v}</text><text x="{x + bw / 2}" y="{base + 80}" fill="#A1A1AA" '
                   f'font-size="44" text-anchor="middle">{name}</text>')
    x = x0 + 3 * (bw + gap)
    svg.append(f'''<defs><linearGradient id="g" x1="0" y1="1" x2="0" y2="0">
        <stop offset="0" stop-color="#8AB4FF"/><stop offset=".45" stop-color="#B79CFF"/>
        <stop offset=".8" stop-color="#FF8FCF"/><stop offset="1" stop-color="#FFB37A" stop-opacity="0"/></linearGradient></defs>
      <rect x="{x}" y="-200" width="{bw}" height="{base + 200}" rx="18" fill="url(#g)"/>
      <text x="{x + bw / 2}" y="{base + 80}" fill="#fff" font-size="44" font-weight="600" text-anchor="middle">GPT-6.3 Astra</text>
      <text x="{x - 40}" y="420" fill="#fff" font-size="150" font-weight="700" text-anchor="end">892</text>
      <text x="{x - 40}" y="490" fill="#A1A1AA" font-size="44" text-anchor="end">(source: trust me)</text>
      <line x1="{x0 - 70}" y1="{base}" x2="{x + bw + 60}" y2="{base}" stroke="#3F3F46" stroke-width="4"/>
      <text transform="translate({x0 - 120} {base - 450}) rotate(-90)" fill="#A1A1AA" font-size="44"
        text-anchor="middle">Score (units: vibes)</text>''')
    body = aurora([(3000, 500, 1400, 900, '#6B4BFF'), (3200, 300, 900, 600, '#FF6FB5')]) + f'''
    <svg style="position:absolute;inset:0" width="3840" height="2160" font-family="Adwaita Sans">{"".join(svg)}</svg>
    <div style="position:absolute;left:300px;top:640px;width:1300px">
      <div class="eyebrow">Benchmarks</div>
      <h1 style="font-size:150px;letter-spacing:-4px;margin-top:30px">GPT-6.3 Astra beats every benchmark.<span class="grad">*</span></h1>
      <div class="sub" style="margin-top:60px;font-size:54px;color:#A1A1AA;line-height:1.45">
        <span class="grad">*</span> Benchmarks we made up, graded by Astra.<br>n&nbsp;=&nbsp;1. We asked it nicely.<br>Bars not to scale. Bars not to anything.</div>
    </div>'''
    return page(body, 'Benchmarks')


LOOP = 2.4          # seconds: the moving "thinking" wallpaper repeats every LOOP (pulse 2.4 s, typing dots 1.2 s)
FPS = 30


def thinking(t=0.0):
    """The page at time t (s): the dot breathes, two rings ripple out of it, the three typing dots blink in turn."""
    tau = 2 * math.pi
    pulse = 0.5 + 0.5 * math.cos(tau * t / LOOP)                        # 1 at t = 0
    r = 110 * (0.90 + 0.10 * pulse)                                      # disc radius, px
    glow = 0.35 + 0.30 * pulse
    rings = ''
    for k in (0, 0.5):                                                   # two ripples, half a loop apart
        ph = (t / LOOP + k) % 1.0
        rr = 120 + ph * 190
        op = 0.30 * (1 - ph) ** 1.5
        rings += (f'<div style="position:absolute;left:{260 - rr}px;top:{260 - rr}px;width:{2 * rr}px;height:{2 * rr}px;'
                  f'border-radius:50%;border:6px solid rgba(255,255,255,{op:.3f})"></div>')
    dots = ''
    for i, c in enumerate(('#B79CFF', '#FF8FCF', '#FFB37A')):
        ph = (t / (LOOP / 2) - i * 0.18) % 1.0                           # each dot hops in turn, 2 hops a loop
        bump = math.sin(math.pi * ph / 0.4) if ph < 0.4 else 0.0
        op, dy = 0.25 + 0.75 * bump, -22 * bump
        dots += (f'<span style="display:inline-block;width:42px;height:42px;border-radius:50%;background:{c};'
                 f'opacity:{op:.3f};margin-left:{22 if i else 18}px;transform:translateY({dy:.1f}px)"></span>')
    body = aurora([(1920, 1080, 1400, 1000, '#24305E'), (1920, 1080, 700, 600, '#3B2A66')]) + f'''
    <div style="position:absolute;right:560px;top:430px;background:#27272A;border-radius:60px;padding:40px 64px;
      font-size:56px;color:#F4F4F5">when is GPT-6.3 actually coming out?</div>
    <div class="center" style="top:700px">
      <div style="position:relative;width:520px;height:520px;margin:0 auto">{rings}
        <div style="position:absolute;left:{260 - r}px;top:{260 - r}px;width:{2 * r}px;height:{2 * r}px;border-radius:50%;
          background:#fff;box-shadow:0 0 140px 40px rgba(183,156,255,{glow:.3f})"></div>
      </div>
      <div style="margin-top:60px;font-size:190px;font-weight:600;letter-spacing:-5px">Thinking{dots}</div>
      <div style="margin-top:10px;font-size:72px;color:#A1A1AA">Thought for 3 weeks ›</div>
    </div>
    <div style="position:absolute;left:820px;right:820px;bottom:250px;height:170px;border-radius:85px;background:#18181B;
      border:2px solid #27272A;display:flex;align-items:center;padding:0 70px;font-size:54px;color:#71717A;gap:40px">
      <span style="flex:1">Ask anything</span>
      <span style="border:2px solid #3F3F46;border-radius:999px;padding:18px 40px;font-size:44px">GPT-6.3 Astra ▾
        &nbsp;<span style="color:#52525B">(not yet)</span></span>
      <span style="width:110px;height:110px;border-radius:50%;background:#3F3F46;display:inline-flex;align-items:center;
        justify-content:center;color:#18181B;font-size:60px">↑</span>
    </div>'''
    return page(body)


def timeline():
    steps = [('Rumored', 'a reply guy “knew”'), ('Leaked', 'one blurry screenshot'), ('Leaked again', 'a less blurry one'),
             ('“Testers”', 'some Codex users, maybe'), ('Vague-posted', 'a single emoji'), ('Soon™', 'any day now'),
             ('Still soon™', 'you are here')]
    x0, x1, y = 520, 3320, 1230
    step = (x1 - x0) / (len(steps) - 1)
    dots, labels = [], []
    for i, (t, s) in enumerate(steps):
        x = x0 + i * step
        last = i == len(steps) - 1
        dots.append(f'<circle cx="{x}" cy="{y}" r="{40 if last else 24}" fill="{"#fff" if last else "#52525B"}"/>')
        if last:
            dots.append(f'<circle cx="{x}" cy="{y}" r="90" fill="none" stroke="#FF8FCF" stroke-width="4" opacity=".6"/>'
                        f'<circle cx="{x}" cy="{y}" r="150" fill="none" stroke="#B79CFF" stroke-width="3" opacity=".3"/>')
        up = i % 2 == 0
        ty = y - 150 if up else y + 190
        if last:
            ty = y - 250                                                  # clear of the rings
        labels.append(f'<text x="{x}" y="{ty}" fill="{"#fff" if last else "#E4E4E7"}" font-size="62" font-weight="600" '
                      f'text-anchor="middle">{t}</text><text x="{x}" y="{ty + 70}" fill="{"#FF8FCF" if last else "#71717A"}" '
                      f'font-size="44" text-anchor="middle">{s}</text>')
    body = aurora([(3300, 1230, 1200, 900, '#7B3FD9'), (3400, 1100, 700, 500, '#FF6FB5')]) + f'''
    <div class="center" style="top:420px"><div class="eyebrow">Release history</div>
      <h1 style="font-size:170px;letter-spacing:-5px;margin-top:30px">The road to GPT-6.3 <span class="grad">Astra</span></h1></div>
    <svg style="position:absolute;inset:0" width="3840" height="2160" font-family="Adwaita Sans">
      <defs><linearGradient id="t" gradientUnits="userSpaceOnUse" x1="{x0}" y1="{y}" x2="{x1}" y2="{y}"><stop offset="0" stop-color="#3F3F46"/>
        <stop offset="1" stop-color="#FF8FCF"/></linearGradient></defs>
      <line x1="{x0}" y1="{y}" x2="{x1}" y2="{y}" stroke="url(#t)" stroke-width="8"/>{"".join(dots)}{"".join(labels)}</svg>
    <div class="center" style="top:1680px"><div class="sub" style="font-size:54px;color:#A1A1AA">Hype: shipped. &nbsp;Model: not shipped.</div></div>'''
    return page(body, 'Research')


def roadmap():
    rows = [('GPT-5', 'shipped (the one with the chart)', '#52525B', '#71717A'),
            ('GPT-6.2 Astra', 'shipped', '#52525B', '#71717A'), ('GPT-6.3 Astra', 'soon™', '#fff', '#FF8FCF'),
            ('GPT-6.3 Astra Pro Max', 'sooner, for $200 a month', '#A1A1AA', '#B79CFF'),
            ('GPT-6.3 Astra Pro Max Ultra', 'even sooner, $2,000 a month', '#A1A1AA', '#B79CFF'),
            ('AGI', 'next week, probably', '#A1A1AA', '#8AB4FF')]
    items = ''
    for i, (name, when, c, wc) in enumerate(rows):
        done = when.startswith('shipped')
        mark = ('<span style="color:#52525B">✓</span>' if done else
                f'<span style="display:inline-block;width:34px;height:34px;border-radius:50%;border:4px solid {wc}"></span>')
        items += (f'<div style="display:flex;align-items:center;gap:60px;padding:42px 0;border-bottom:2px solid #1F1F23">'
                  f'<div style="width:60px;text-align:center;font-size:56px">{mark}</div>'
                  f'<div style="flex:1;font-size:84px;font-weight:600;letter-spacing:-2px;color:{c}">{name}</div>'
                  f'<div style="font-size:56px;color:{wc}">{when}</div></div>')
    body = aurora([(700, 1700, 1600, 900, '#2B4BC9'), (3300, 600, 1300, 900, '#8E4BFF')]) + f'''
    <div style="position:absolute;left:520px;right:520px;top:380px">
      <div class="eyebrow">Roadmap</div>
      <h1 style="font-size:150px;letter-spacing:-4px;margin:20px 0 50px">What’s next</h1>{items}
      <div style="margin-top:50px;font-size:44px;color:#71717A">Forward-looking hype. Dates are vibes. Every version is “a leap”.</div></div>'''
    return page(body, 'Products')


def capacity():
    body = aurora([(1920, 1000, 2200, 800, '#3A2A8C'), (1920, 1100, 1200, 500, '#C2417F')]) + '''
    <div class="center" style="top:560px">
      <div style="margin:0 auto 70px;width:150px;height:150px">''' + spinner(150, '#fff') + '''</div>
      <h1 style="font-size:250px">We’re at <span class="grad">capacity</span>.</h1>
      <div class="sub" style="margin-top:60px">GPT-6.3 Astra is experiencing unprecedented hype<br>and zero releases.</div>
      <div class="sub" style="margin-top:14px;color:#A1A1AA">Please try again in 2027.</div>
      <div style="margin:110px auto 0;width:1500px;text-align:left">
        <div style="display:flex;justify-content:space-between;font-size:46px;color:#A1A1AA">
          <span>Your place in line</span><span style="color:#fff;font-weight:600">#4,812,337</span></div>
        <div style="margin-top:30px;height:22px;border-radius:11px;background:#27272A;overflow:hidden">
          <div style="width:1.2%;height:100%;background:linear-gradient(90deg,#8AB4FF,#FF8FCF)"></div></div>
      </div>
      <div style="display:inline-block;margin-top:100px;background:#fff;color:#000;border-radius:999px;padding:34px 80px;
        font-size:50px;font-weight:500">Notify me when it’s real</div>
    </div>'''
    return page(body)


PAGES = [('1-coming-soon', coming_soon), ('2-benchmarks', benchmarks), ('3-thinking', thinking),
         ('4-the-road', timeline), ('5-roadmap', roadmap), ('6-at-capacity', capacity)]


def render(html, png, chrome, size=(3840, 2160)):
    """One page as a PNG of size (the page is laid out at 3840 x 2160 CSS px and scaled)."""
    with tempfile.TemporaryDirectory() as tmp:
        src = Path(tmp) / 'page.html'
        src.write_text(html)
        shot = Path(tmp) / 'shot.png'
        scale = size[0] / 3840
        subprocess.run([chrome, '--headless=new', '--disable-gpu', '--hide-scrollbars', f'--force-device-scale-factor={scale}',
                        '--window-size=3840,2160', '--default-background-color=000000ff',
                        f'--user-data-dir={tmp}/profile', f'--screenshot={shot}', f'file://{src}'],
                       check=True, capture_output=True, timeout=180)
        from PIL import Image
        im = Image.open(shot).convert('RGB')
        if im.size != size:
            sys.exit(f'{png.name}: Chromium gave {im.size}, not {size}')
        dither(im).save(png, optimize=size[0] == 3840)


def dither(im):
    """Fixed fine noise (TPDF, about +-2 levels, the same every frame): hides the 8-bit steps in the dark glow."""
    import numpy as np
    from PIL import Image
    a = np.asarray(im).astype(np.float32)
    rng = np.random.default_rng(7)
    n = (rng.random(a.shape[:2], dtype=np.float32) - rng.random(a.shape[:2], dtype=np.float32)) * 2.0
    return Image.fromarray(np.clip(a + n[..., None] + 0.5, 0, 255).astype(np.uint8))


def video(fn, mp4, chrome):
    """A seamless LOOP-second loop of fn(t) at 2560 x 1440, FPS frames a second (H.264, like Good Trip's loops)."""
    n = round(LOOP * FPS)
    with tempfile.TemporaryDirectory() as tmp:
        for k in range(n):
            render(fn(k / FPS), Path(tmp) / f'f{k:04d}.png', chrome, (2560, 1440))
        subprocess.run(['ffmpeg', '-v', 'error', '-y', '-framerate', str(FPS), '-i', f'{tmp}/f%04d.png', '-c:v', 'libx264',
                        '-preset', 'slow', '-tune', 'grain', '-crf', '14', '-pix_fmt', 'yuv420p', '-movflags', '+faststart', str(mp4)],
                       check=True)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out')
    ap.add_argument('--only', type=int)
    ap.add_argument('--keep-html')
    ap.add_argument('--preview', help='also write the first page at 1280 x 720 here')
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
        if fn is thinking:                                                   # the moving one
            video(fn, out / f'{name}.mp4', chrome)
            print(out / f'{name}.mp4')
            continue
        render(html, out / f'{name}.png', chrome)
        print(out / f'{name}.png')
        if i == 1 and a.preview:
            from PIL import Image
            Image.open(out / f'{name}.png').resize((1280, 720), Image.LANCZOS).save(a.preview)


if __name__ == '__main__':
    main()
