# Grok 5

An Omarchy theme that is a parody of xAI and its Grok 5, the model promised "before the end of this year" in August
2025 and then given four more dates, while the company itself got two new names. Six pages in their own style, black,
white type and a rocket-launch orange glow, each telling the joke a different way. Black background, neutral greys,
launch orange as the accent, and the window border burning from amber into orange.

This is satire. It is not made by, endorsed by or affiliated with xAI, SpaceX or X. The mark beside the company name is
our own drawing (a ring with a slash through it), not xAI's logo. The quotes and dates are real (sources below); the
jokes around them are ours.

| Wallpaper | The joke |
|---|---|
| `1-crushingly-good` | "Grok 5: out before the end of this year and it will be crushingly good." Said 7 August 2025; it is now December 2026. Which year? |
| `2-launch` | A moving wallpaper (a seamless 4 s loop, 2560 x 1440): launch attempt #5 counts down T−3, T−2, T−1, ignition… SCRUBBED. New target: T−2 weeks. Then again |
| `3-approaching-five` | Grok 4.20, 4.5, 4.6, 4.7, 4.8 (beta, "another week or two"), 4.9, 4.99, 4.999…: like a limit in maths, closer every month, never 5. "That will be Grok 5" (AGI) |
| `4-new-name` | xAI, X.AI Holdings, bought by SpaceX, SpaceXAI, SpaceXSI, and next year ???. New names in 2026: 2. Grok 5s shipped: 0 |
| `5-nutrition-facts` | A food label for Grok 5: serving size 1 promise, 6 trillion parameters (claimed), AGI 100% (per a reply), release dates met 0%, distilled from OpenAI "partly" (said in court). May contain traces of GPT |
| `6-mission-status` | Every promised date as a launch board: three MISSED, two PENDING. On time so far: 0 of 3 |

What was true when the theme was made (11 December 2026):

- Promised dates for Grok 5, all from Elon Musk: "out before the end of this year and it will be crushingly good"
  (X post, 7 August 2025); "Grok 5 in a few months" (X post, 9 December 2025); "5 is Q1" (Moonshots podcast,
  6 January 2026); "before the end of this year" (SpaceX Q2 2026 earnings call, 4 August 2026); "maybe that happens in
  2 or 3 months" (X post, 10 November 2026). The first three dates passed with no Grok 5
  ([twoweeks.lol](https://twoweeks.lol/predictions/grok-5-release/)).
- The newest released model was Grok 4.7 (21 September 2026); Grok 4.8 was in a limited rollout with "another week or
  two of polish" promised on 17 November 2026; Musk said "That will be Grok 5" to a post calling Grok 5 AGI
  (14 September 2026); the 6-trillion-parameter size is his claim, not measured
  ([Fello AI](https://felloai.com/all-we-know-so-far-about-grok-5/),
  [twoweeks.lol](https://twoweeks.lol/predictions/grok-5-release/)).
- SpaceX bought xAI on 2 February 2026; the company was renamed SpaceXAI in July 2026 and SpaceXSI in October 2026;
  in April 2026, in Musk v. Altman, Musk said Grok was "partly" trained by distilling OpenAI models
  ([Wikipedia](https://en.wikipedia.org/wiki/SpaceXAI)).

```
src/build grok-5          # the six pages, drawn by headless Chromium (src/grok/build.py)
./install grok-5
omarchy theme set grok-5
```

## Screensaver

![The Grok 5 screensaver](../../docs/images/screensavers/grok-5.png)

`screensaver.txt` is the big "Grok 5" of the `1-crushingly-good` wallpaper redrawn as braille text art
(`src/asciiart.py`). `./install` copies it with the theme; once [extras/screensaver](../../extras/screensaver/README.md)
is set up, Omarchy's screensaver shows it with an animated effect (laser etch, matrix rain, VHS glitch and others),
so Grok 5 is always on your screen, if nowhere else.

## Credits and licences

All six wallpapers are made here (`src/grok/build.py` + `page.css`, the type is Adwaita Sans and JetBrains Mono,
both shipped with Omarchy) and are [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) by CompilingThings.
"xAI", "Grok", "SpaceX" and "X" are named here only to say who the parody is about.
