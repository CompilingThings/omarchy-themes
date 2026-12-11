#!/usr/bin/env python3
"""Grok 5: six parody pages about xAI's Grok 5, promised for the end of 2025, then "a few months", then Q1 2026, then the
end of 2026, then "2 or 3 months" (every date a public statement, sources in themes/grok-5/README.md). Each page is
HTML + page.css, rendered at 3840 x 2160 by headless Chromium, then saved as PNG; 2-launch moves (a countdown that
scrubs at zero and resets to two weeks): a seamless 4 s loop at 2560 x 1440, 30 fps, H.264 (needs ffmpeg).

    python3 src/grok/build.py <out backgrounds dir> [--only N] [--keep-html DIR]

Needs what src/astra/build.py needs (its render, dither and loop code is used from there): chromium, Pillow, numpy,
Adwaita Sans and JetBrainsMono Nerd Font.
The mark next to the company name is our own drawing (a ring with a slash through it), not xAI's logo.
"""
import argparse
import importlib.util
import math
import os
import shutil
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
CSS = (HERE / 'page.css').read_text()
_spec = importlib.util.spec_from_file_location('astra_build', HERE.parent / 'astra' / 'build.py')
astra = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(astra)
FINE = 'A LabZero parody. Not affiliated with xAI, SpaceX or X. The quotes are real. So are the dates. All of them.'
ORANGE, RED, AMBER = '#FF6A1A', '#FF3B30', '#FFB020'


def mark(size=64, colour='#fff'):
    """A ring with a slash through it: the parody mark."""
    return (f'<svg width="{size}" height="{size}" viewBox="0 0 100 100"><circle cx="50" cy="50" r="34" fill="none" '
            f'stroke="{colour}" stroke-width="9"/><line x1="18" y1="90" x2="86" y2="8" stroke="{colour}" stroke-width="9" '
            f'stroke-linecap="round"/></svg>')


def nav(active=''):
    links = ['Grok', 'API', 'Company', 'Careers', 'Release dates']
    items = ''.join(f'<span style="color:{"#fff" if l == active else "#8A8A8A"}">{l}</span>' for l in links)
    return (f'<div class="nav"><div class="brand">{mark(66)}<s>xAI</s><s>SpaceXAI</s>SpaceXSI</div>'
            f'<div class="links">{items}</div><div class="pill">Try Grok 5 &nbsp;·&nbsp; in 2 weeks</div></div>')


def aurora(blobs):
    return astra.aurora(blobs)


def page(body, active=''):
    return (f'<!DOCTYPE html><html><head><meta charset="utf-8"><style>{CSS}</style></head><body>'
            f'{body}{nav(active)}<div class="fine">{FINE}</div></body></html>')


# ---------------------------------------------------------------- the six pages

def crushingly_good():
    """The hero: the August 2025 promise, read in December 2026."""
    body = aurora([(1920, 1250, 2600, 900, '#5A1A08'), (1920, 1150, 1300, 600, ORANGE)]) + f'''
    <div class="center" style="top:470px">
      <div class="eyebrow">Introducing</div>
      <h1 style="font-size:520px;letter-spacing:-20px;margin-top:20px">Grok <span class="hot">5</span></h1>
      <div class="sub" style="margin-top:40px;font-size:96px;letter-spacing:-2px;color:#fff">“Out before the end of this year
        and it will be crushingly good.”</div>
      <div class="mono" style="margin-top:70px;font-size:50px;color:#8A8A8A">said 7 August 2025 &nbsp;·&nbsp; it is now December 2026
        &nbsp;·&nbsp; <span style="color:{ORANGE}">which year?</span></div>
    </div>'''
    return page(body, 'Grok')


LOOP = 4.0          # seconds: the countdown wallpaper repeats every LOOP
FPS = 30


def launch(t=0.0):
    """The launch page at time t (s): T-3, T-2, T-1 (0.75 s each), ignition at T-0 (the glow swells), then SCRUBBED and
    the new date, two weeks out, until the loop starts again at T-3."""
    if t < 2.25:
        n = 3 - int(t / 0.75)
        clock, status, scol = f'T−00:00:0{n}', 'Countdown nominal', '#8A8A8A'
        heat = 0.15 + 0.25 * (t / 2.25)
    elif t < 2.7:
        clock, status, scol = 'T−00:00:00', 'Ignition', ORANGE
        heat = 0.4 + 0.6 * (t - 2.25) / 0.45
    else:
        clock, status, scol = 'SCRUBBED', 'New target: T−2 weeks', RED
        heat = max(0.0, 1.0 - (t - 2.7) / 0.5) * 0.9
    scrub = t >= 2.7
    flick = 0.85 + 0.15 * math.sin(t * 37.0) if 2.25 <= t < 2.7 else 1.0     # the flame flickers at ignition
    glow = (f'<div style="position:absolute;left:{1920 - 1300}px;top:{1500 - 520}px;width:2600px;height:1040px;'
            f'border-radius:50%;background:{ORANGE};filter:blur(240px);opacity:{heat * flick:.3f}"></div>'
            f'<div style="position:absolute;left:{1920 - 600}px;top:{1600 - 260}px;width:1200px;height:520px;'
            f'border-radius:50%;background:#FFD27A;filter:blur(160px);opacity:{max(0.0, heat - 0.4) * flick:.3f}"></div>')
    size = 330 if not scrub else 360
    col = '#fff' if not scrub else RED
    body = glow + f'''
    <div class="center" style="top:520px">
      <div class="eyebrow">Grok 5 · launch attempt #5</div>
      <div class="mono" style="margin-top:80px;font-size:{size}px;font-weight:700;letter-spacing:-10px;color:{col}">{clock}</div>
      <div class="mono" style="margin-top:50px;font-size:72px;color:{scol}">{status}</div>
    </div>
    <div class="center mono" style="top:1690px;font-size:46px;color:#5A5A5A">Previous attempts: end of 2025 · “a few months” · Q1 2026 ·
      end of 2026 · “2 or 3 months”</div>'''
    return page(body)


def approaching():
    """Version creep: the 4.x releases crowd towards 5 like a limit."""
    x0, x1, y = 520, 3320, 1260
    pos = lambda v: x0 + (x1 - x0) * (1 - (5 - v) / 0.6) if v < 4.9 else None
    ticks = [(4.4, '4.20', 'Feb 2026'), (4.5, '4.5', 'Jul 2026'), (4.6, '4.6', 'Aug 2026'), (4.7, '4.7', 'Sep 2026')]
    svg = [f'<line x1="{x0}" y1="{y}" x2="{x1}" y2="{y}" stroke="#3A3A3A" stroke-width="6"/>']
    for v, name, when in ticks:
        x = pos(v)
        svg.append(f'<circle cx="{x}" cy="{y}" r="22" fill="#BDBDBD"/>'
                   f'<text x="{x}" y="{y - 90}" fill="#fff" font-size="78" font-weight="600" text-anchor="middle">{name}</text>'
                   f'<text x="{x}" y="{y + 120}" fill="#6A6A6A" font-size="44" text-anchor="middle">{when}</text>')
    # 4.8 (beta), 4.9, then the 9s pile up against 5
    x48, x49 = pos(4.8), pos(4.88)
    svg.append(f'<circle cx="{x48}" cy="{y}" r="22" fill="none" stroke="{AMBER}" stroke-width="6"/>'
               f'<text x="{x48}" y="{y - 90}" fill="{AMBER}" font-size="78" font-weight="600" text-anchor="middle">4.8</text>'
               f'<text x="{x48}" y="{y + 120}" fill="{AMBER}" font-size="44" text-anchor="middle">beta, “a week or two”</text>'
               f'<circle cx="{x49}" cy="{y}" r="18" fill="none" stroke="#6A6A6A" stroke-width="5"/>'
               f'<text x="{x49}" y="{y - 330}" fill="#BDBDBD" font-size="64" font-weight="600" text-anchor="middle">4.9</text>'
               f'<line x1="{x49}" y1="{y - 300}" x2="{x49}" y2="{y - 40}" stroke="#3A3A3A" stroke-width="3"/>')
    xn = x49
    for k in range(2, 9):                                              # 4.99, 4.999, ... halving the gap to 5
        xn = xn + (x1 - xn) / 2
        svg.append(f'<line x1="{xn:.1f}" y1="{y - 34 + k * 2}" x2="{xn:.1f}" y2="{y + 34 - k * 2}" stroke="#6A6A6A" stroke-width="4"/>')
        if k <= 4:
            svg.append(f'<text x="{xn:.1f}" y="{y - 70 - (k - 1) * 70}" fill="#6A6A6A" font-size="{50 - k * 4}" '
                       f'text-anchor="middle" font-family="JetBrainsMono Nerd Font">4.{"9" * k}</text>')
    svg.append(f'<circle cx="{x1}" cy="{y}" r="44" fill="none" stroke="{ORANGE}" stroke-width="8" stroke-dasharray="14 12"/>'
               f'<text x="{x1}" y="{y + 150}" fill="{ORANGE}" font-size="96" font-weight="700" text-anchor="middle">5</text>'
               f'<text x="{x1}" y="{y + 220}" fill="#8A8A8A" font-size="44" text-anchor="middle">“That will be Grok 5” (AGI)</text>')
    body = aurora([(3300, 1260, 1000, 800, '#4A1606')]) + f'''
    <div class="center" style="top:420px"><div class="eyebrow">Versioning</div>
      <h1 style="font-size:180px;letter-spacing:-6px;margin-top:30px">Approaching Grok <span class="hot">5</span></h1>
      <div class="sub" style="margin-top:30px;color:#8A8A8A">Like a limit in maths: closer every month, never there.</div></div>
    <svg style="position:absolute;inset:0" width="3840" height="2160" font-family="Adwaita Sans">{"".join(svg)}</svg>'''
    return page(body, 'Grok')


def rebrand():
    """Names shipped vs models shipped."""
    rows = [('2023', 'xAI', 'founded'), ('Mar 2025', 'X.AI Holdings', 'merged with X'),
            ('Feb 2026', 'xAI', 'bought by SpaceX'), ('Jul 2026', 'SpaceXAI', 'rebrand'),
            ('Oct 2026', 'SpaceXSI', 'rebrand again'), ('2027', '???', 'in 2 weeks')]
    items = ''
    for i, (when, name, what) in enumerate(rows):
        last = i == len(rows) - 1
        cur = i == len(rows) - 2
        c = ORANGE if cur else ('#5A5A5A' if last else '#6A6A6A')
        deco = '' if cur or last else 'text-decoration:line-through;text-decoration-thickness:6px;'
        items += (f'<div style="display:flex;align-items:baseline;gap:70px;padding:34px 0;border-bottom:2px solid #1A1A1A">'
                  f'<div class="mono" style="width:330px;font-size:48px;color:#6A6A6A">{when}</div>'
                  f'<div style="flex:1;font-size:96px;font-weight:600;letter-spacing:-3px;color:{"#fff" if cur else c};{deco}">{name}</div>'
                  f'<div style="font-size:52px;color:{c}">{what}</div></div>')
    body = aurora([(700, 1700, 1500, 800, '#3A1206'), (3300, 500, 1100, 700, '#2A2A2A')]) + f'''
    <div style="position:absolute;left:520px;right:520px;top:370px">
      <div class="eyebrow">Company</div>
      <h1 style="font-size:150px;letter-spacing:-4px;margin:20px 0 40px">New name. Same Grok.</h1>{items}
      <div style="display:flex;gap:120px;margin-top:60px;font-size:60px;font-weight:600">
        <div>New names in 2026: <span style="color:{ORANGE}">2</span></div>
        <div>Grok 5s shipped: <span style="color:{RED}">0</span></div></div></div>'''
    return page(body, 'Company')


def nutrition():
    """A food label for Grok 5."""
    line = lambda a, b, bold=False, rule=4: (f'<div style="display:flex;justify-content:space-between;border-top:{rule}px solid #000;'
                                             f'padding:14px 0;font-weight:{800 if bold else 400}"><span>{a}</span><span>{b}</span></div>')
    label = (f'<div style="position:absolute;left:1270px;top:340px;width:1300px;transform:scale(1.22);transform-origin:50% 0;background:#F5F5F5;color:#000;padding:44px 54px;'
             f'font-family:Helvetica,\'Adwaita Sans\',sans-serif;font-size:50px;border:6px solid #000">'
             f'<div style="font-size:150px;font-weight:900;letter-spacing:-4px;line-height:1">Nutrition Facts</div>'
             f'<div style="font-size:52px;margin-top:10px">Grok 5 &nbsp;·&nbsp; serving size: 1 promise</div>'
             f'<div style="border-top:26px solid #000;margin-top:18px"></div>'
             + line('<b>Parameters</b>', '6 trillion (claimed)', rule=0)
             + line('<b>AGI</b>', '100% (per a reply)')
             + line('<b>Crushingly good</b>', 'not yet measured')
             + line('<b>Release dates given</b>', '5')
             + line('&nbsp;&nbsp;&nbsp;&nbsp;Release dates met', '0%')
             + line('<b>Distilled from OpenAI</b>', '“partly” (said in court)')
             + line('<b>New company names</b>', '2 this year')
             + f'<div style="border-top:16px solid #000;margin-top:10px;padding-top:20px;font-size:40px;line-height:1.35">'
               f'<b>Ingredients:</b> hype, gas turbines, a 6-trillion-parameter promise, the number 4 (repeated), '
               f'two weeks. <b>May contain traces of GPT.</b></div></div>')
    body = aurora([(1920, 1100, 2400, 1200, '#3A1206')]) + label
    return page(body, 'API')


def mission_status():
    """Every promised date, as a launch board."""
    rows = [('07 AUG 2025', 'X post', '“out before the end of this year”', 'END 2025', 'MISSED', RED),
            ('09 DEC 2025', 'X post', '“Grok 5 in a few months”', '2026', 'MISSED', RED),
            ('06 JAN 2026', 'podcast', '“5 is Q1”', 'Q1 2026', 'MISSED', RED),
            ('04 AUG 2026', 'earnings', '“before the end of this year”', 'END 2026', 'T−20 DAYS', AMBER),
            ('10 NOV 2026', 'X post', '“maybe … in 2 or 3 months”', 'FEB 2027?', 'PENDING', AMBER)]
    head = ('<div class="mono" style="display:flex;gap:50px;padding:0 0 26px;font-size:40px;color:#5A5A5A;'
            'border-bottom:3px solid #2A2A2A"><span style="width:380px">SAID</span><span style="width:330px">WHERE</span>'
            '<span style="flex:1">PROMISE</span><span style="width:320px">DUE</span><span style="width:330px;text-align:right">STATUS</span></div>')
    items = ''
    for said, where, what, due, status, c in rows:
        items += (f'<div class="mono" style="display:flex;gap:50px;align-items:center;padding:38px 0;font-size:52px;'
                  f'border-bottom:2px solid #1A1A1A"><span style="width:380px;color:#8A8A8A">{said}</span>'
                  f'<span style="width:330px;color:#6A6A6A">{where}</span>'
                  f'<span style="flex:1;color:#fff;font-family:\'Adwaita Sans\';font-size:60px">{what}</span>'
                  f'<span style="width:320px;color:#BDBDBD">{due}</span>'
                  f'<span style="width:330px;text-align:right;color:{c};font-weight:700">{status}</span></div>')
    body = aurora([(3200, 700, 1100, 800, '#4A1606')]) + f'''
    <div style="position:absolute;left:300px;right:300px;top:380px">
      <div class="eyebrow">Release dates</div>
      <h1 style="font-size:150px;letter-spacing:-4px;margin:20px 0 70px">Grok 5 mission status</h1>{head}{items}
      <div class="mono" style="margin-top:56px;font-size:52px;color:#BDBDBD">On time so far: <span style="color:{RED}">0 of 3</span>
        &nbsp;·&nbsp; Newest model: Grok 4.7 &nbsp;·&nbsp; Next: Grok 4.8, “another week or two”</div></div>'''
    return page(body, 'Release dates')


PAGES = [('1-crushingly-good', crushingly_good), ('2-launch', launch), ('3-approaching-five', approaching),
         ('4-new-name', rebrand), ('5-nutrition-facts', nutrition), ('6-mission-status', mission_status)]
MOVING = {launch}


def video(fn, mp4, chrome):
    astra.LOOP, astra.FPS = LOOP, FPS          # astra.video renders LOOP x FPS frames of fn(t)
    astra.video(fn, mp4, chrome)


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
        if fn in MOVING:
            video(fn, out / f'{name}.mp4', chrome)
            print(out / f'{name}.mp4')
            continue
        astra.render(html, out / f'{name}.png', chrome)
        print(out / f'{name}.png')
        if i == 1 and a.preview:
            from PIL import Image
            Image.open(out / f'{name}.png').resize((1280, 720), Image.LANCZOS).save(a.preview)


if __name__ == '__main__':
    main()
