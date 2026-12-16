# Gemini 4 Argon

An Omarchy theme that is a parody of Google's AI years. Google is doing well, so this one is not about missed dates:
it is about the names (Bard, then Gemini; model IDs like `gemini-2.5-pro-preview-05-06`; a family named after
chemical elements), the speed (its newest top model was deprecated seven weeks after launch) and the graveyard. Six
pages in their own style, black, white type and the blue-violet-rose Gemini glow. Black background, neutral greys,
Google blue as the accent, and the window border running through blue, red, yellow and green.

This is satire. It is not made by, endorsed by or affiliated with Google. The mark beside the product name is our own
drawing (a small tombstone), not Google's or Gemini's logo. The names, dates and numbers are real (sources below); the
jokes around them are ours.

| Wallpaper | The joke |
|---|---|
| `1-gemini-4-argon` | "Introducing Gemini 4 Argon. Our newest advanced model, for complex tasks." Released 13 Oct 2026, deprecated 1 Dec 2026, replaced by Carbon on 15 Dec. DEPRECATED |
| `2-ai-overview` | A moving wallpaper (a seamless 6 s loop, 2560 x 1440): "how many rocks should I eat" is typed into a search box, and the AI Overview answers: at least one small rock per day, citing The Onion. Also recommended: non-toxic glue, to keep the cheese on pizza |
| `3-periodic-table` | The Gemini 4 periodic table: Hydrogen, Carbon, Neon, Argon (RIP) and a dashed "?" for the next one. Four new models in 36 days. Half-life of a frontier model: about seven weeks |
| `4-model-names` | "Name it like a file": a terminal listing real model IDs, from `gemini-exp-1114` through three `gemini-2.5-pro-preview-*` to `gemini-3.1-pro-preview-customtools`, and then a banana |
| `5-graveyard` | Tombstones: Google Reader, Google+, Stadia, Bard (renamed), Gemini CLI + Code Assist, Gemini 4 Argon. Killed by Google so far: 312. Next: Jules, December 2026 |
| `6-in-fairness` | "is google losing the ai race" — AI Overview: No. Annoyingly, no. 950 million Gemini users a month, Cloud +82% in a year, the transformer invented at Google in 2017. Earlier: Bard's first ad got a fact wrong and Alphabet lost $100 billion that day |

What was true when the theme was made (11 December 2026):

- Gemini 4 Argon became generally available on 13 October 2026 ("our newest advanced model" in the Gemini app);
  its deprecation was announced on 1 December 2026, with requests routed to `gemini-4-carbon` from 15 December.
  Carbon (10 Nov), Hydrogen (12 Nov) and Neon (18 Nov) followed; `gemini-nano-banana-3` came out on 8 December
  ([Gemini API changelog](https://aistudio.google.com/docs/changelog), [Gemini release notes](https://gemini.google/release-notes/)).
  Argon, Carbon, Hydrogen and Neon are 36 days apart, first to last.
- The older model IDs on `4-model-names` are from the same changelog (2024-2026).
- In May 2024 AI Overviews suggested eating small rocks (from a 2021 article in The Onion) and adding glue to pizza
  sauce (from an old Reddit joke) ([The Register](https://www.theregister.com/2024/05/31/google_ai_search_update/),
  [Google](https://blog.google/products/search/ai-overviews-update-may-2024/)).
- [Killed by Google](https://killedbygoogle.com/) counted 312 discontinued products, including Gemini CLI and Code
  Assist (2025-2026), with Jules scheduled for December 2026. Bard was renamed Gemini in February 2024.
- The Gemini app had 950 million monthly users and Google Cloud revenue grew 82% (Alphabet Q2 2026,
  [TechCrunch](https://techcrunch.com/2026/07/23/google-closes-in-on-another-billion-user-product-with-gemini/)).
  The transformer was introduced by Google researchers in "Attention Is All You Need" (2017). On 8 February 2023
  Bard's first demo ad wrongly said the James Webb telescope took the first picture of a planet outside the solar
  system, and Alphabet lost about $100 billion in market value that day
  ([NPR](https://www.npr.org/2023/02/09/1155650909/google-chatbot--error-bard-shares)).

```
src/build gemini-4-argon          # the six pages, drawn by headless Chromium (src/google/build.py)
./install gemini-4-argon
omarchy theme set gemini-4-argon
```

## Screensaver

![The Gemini 4 Argon screensaver](../../docs/images/screensavers/gemini-4-argon.png)

`screensaver.txt` is the big "Gemini 4 Argon" of the `1-gemini-4-argon` wallpaper redrawn as braille text art
(`src/asciiart.py`). `./install` copies it with the theme; once [extras/screensaver](../../extras/screensaver/README.md)
is set up, Omarchy's screensaver shows it with an animated effect (laser etch, matrix rain, VHS glitch and others),
which may outlive the model.

## Credits and licences

All six wallpapers are made here (`src/google/build.py` + `page.css`, the type is Adwaita Sans and JetBrains Mono,
both shipped with Omarchy) and are [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) by CompilingThings.
"Google", "Gemini", "Bard", "AI Overviews" and the product names on the tombstones are named here only to say who the
parody is about.
