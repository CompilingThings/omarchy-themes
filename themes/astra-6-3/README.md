# Astra 6.3

An Omarchy theme that is a parody of OpenAI and its GPT-6.3 Astra, the model that was everywhere in December 2026
except released: leaks, "testers say" posts, a benchmark score nobody could source, betting markets on the launch
date, and no announcement. Six fake OpenAI launch pages in their own style, black pages, big clean type and the soft
blue-violet-pink-peach launch glow, each telling the joke a different way. Black background, zinc greys, the hype pink
as the accent, and the window border running through the launch gradient.

This is satire. It is not made by, endorsed by or affiliated with OpenAI. The mark beside the "OpenAI" name is our
own drawing (a six-arm loading spinner), not OpenAI's logo, and every number on the pages is a joke, not a claim.

| Wallpaper | The joke |
|---|---|
| `1-coming-soon` | "Introducing GPT-6.3 Astra. Our most capable model ever. Again. Allegedly." The countdown reads 00:00:00:00. Launching soon™, any day now, probably, ok, 2027 |
| `2-benchmarks` | GPT-6.3 Astra beats every benchmark: its bar goes off the chart, behind the "Try Astra" button, at 892 (source: trust me). On benchmarks it made up and graded itself |
| `3-thinking` | A moving wallpaper (a seamless 2.4 s loop, 2560 x 1440): "When is GPT-6.3 actually coming out?" The dot breathes, rings ripple out of it and the three typing dots hop: Thinking… Thought for 3 weeks. The model picker says "(not yet)" |
| `4-the-road` | The road to GPT-6.3 Astra: rumored, leaked, leaked again, "testers", vague-posted, soon™, still soon™ (you are here). Hype: shipped. Model: not shipped |
| `5-roadmap` | GPT-5 shipped (the one with the chart: its August 2025 launch showed a bar chart drawn out of scale), GPT-6.2 Astra shipped; 6.3 Astra soon™; 6.3 Astra Pro Max sooner, for $200 a month; Pro Max Ultra even sooner, $2,000 a month; AGI next week, probably |
| `6-at-capacity` | "We're at capacity. GPT-6.3 Astra is experiencing unprecedented hype and zero releases. Please try again in 2027." You are #4,812,337 in line |

What was true when the theme was made (11 December 2026): OpenAI had not announced GPT-6.3 Astra; its API model list
ended at GPT-6.2 Astra; reports of testers and some Codex users being routed to it were unconfirmed; one post claimed
a benchmark score of 892 with no source ([penchan.co](https://penchan.co/en/ai/chatgpt/gpt-6-3-astra/),
[TestingCatalog](https://www.testingcatalog.com/openai-routes-some-codex-users-to-gpt-6-3-astra/),
[cellcog.ai](https://cellcog.ai/blog/gpt-6-3-astra-release-date/)).

```
src/build astra-6-3       # the six pages, drawn by headless Chromium (src/astra/build.py)
./install astra-6-3
omarchy theme set astra-6-3
```

## Screensaver

![The Astra 6.3 screensaver](../../docs/images/screensavers/astra-6-3.png)

`screensaver.txt` is the pulsing dot and "Thinking…" of the `3-thinking` wallpaper redrawn as braille text art
(`src/asciiart.py`). `./install` copies it with the theme; once [extras/screensaver](../../extras/screensaver/README.md)
is set up, Omarchy's screensaver shows it with an animated effect (laser etch, matrix rain, VHS glitch and others),
so the model keeps thinking while you are away.

## Credits and licences

All six wallpapers are made here (`src/astra/build.py` + `page.css`, the type is Adwaita Sans and JetBrains Mono,
both shipped with Omarchy) and are [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) by CompilingThings.
"OpenAI", "GPT" and "GPT-6.3 Astra" are named here only to say who the parody is about.
