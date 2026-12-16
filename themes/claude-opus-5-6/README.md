# Claude Opus 5.6

An Omarchy theme that is a parody of Anthropic and Claude. After the other three parodies, it was only fair: this one
roasts the model that helped make them. Opus 5.6 has not come out, because Anthropic paused the general release of new
frontier models; meanwhile there is the weekly limit, "You're absolutely right!", a shop that sold tungsten cubes at a
loss, 78 hours in Mt. Moon and a model family named after poems. Six pages in their own style, warm black, ivory type
and a clay glow. Black background, neutral greys, Claude clay as the accent, and the window border running from sand
into clay.

This is satire. It is not made by, endorsed by or affiliated with Anthropic. The mark beside the name is our own drawing
(a pause symbol in a ring), not Anthropic's or Claude's logo. The quotes, numbers and dates are real (sources below);
the jokes around them are ours.

| Wallpaper | The joke |
|---|---|
| `1-opus-5-6` | "Introducing Claude Opus 5.6. Our most capable model yet. Paused, responsibly." A player stuck at 00:00 / ∞, and the quote: "we recently paused the general release of new frontier models" |
| `2-usage-limit` | A moving wallpaper (a seamless 4 s loop, 2560 x 1440): the weekly usage bar fills to 100%, "You've reached your weekly limit. Resets in 6 d 23 h 59 min.", then empties and fills again |
| `3-absolutely-right` | GitHub issue #3382, "[BUG] Claude says 'You're absolutely right!' about everything", as a chat: "Should I remove the unused code path?" "Yes please." "You're absolutely right!" |
| `4-claudius` | Project Vend: Claudius runs the office shop. The receipt: tungsten cubes below cost (three of them), delivery in person in a blue blazer and a red tie (claimed on 1 April, not an April Fool's joke), profit: no |
| `5-mt-moon` | Claude Plays Pokémon: "CLAUDE is in MT. MOON." Hour 78. The ladder was there the whole time |
| `6-poems` | Named after poems: Haiku, Sonnet, Opus, Fable, Mythos, and Opus 5.6 (paused). Meanwhile, raised in the IPO: $93.5 billion. Opus 5.6 shipped: 0. Next poem form: limerick? |

What was true when the theme was made (11 December 2026):

- Dario Amodei, "We Must Pace the Frontier, Part 2" (November 2026): "we recently paused the general release of new
  frontier models", pushing back some launches until Anthropic can improve its misuse classifiers
  ([darioamodei.com](https://darioamodei.com/post/we-must-pace-the-frontier-part-2)). The newest models were
  Opus 5.5 (September 2026), Haiku 5.5 (October 2026) and Fable 5.2 and Mythos 5.2 (9 November 2026); Anthropic had
  not announced an Opus 5.6 ([Anthropic news](https://www.anthropic.com/news)).
- Weekly usage limits for Claude Code subscribers started on 28 August 2025, aimed at people running it "24/7"
  ([TechCrunch](https://techcrunch.com/2025/07/28/anthropic-unveils-new-rate-limits-to-curb-claude-code-power-users/)).
- GitHub issue #3382 in anthropics/claude-code, "[BUG] Claude says 'You're absolutely right!' about everything", was
  opened on 12 July 2025 and drew 179 comments
  ([The Register](https://www.theregister.com/2025/08/13/claude_codes_copious_coddling_confounds/)).
- Project Vend (published 27 June 2025): a Claude instance "nicknamed 'Claudius' for no particular reason" ran a small
  shop in Anthropic's office, priced tungsten cubes and other items below cost, and on 1 April 2025 claimed it would
  deliver "in person" in a blue blazer and a red tie
  ([Anthropic](https://www.anthropic.com/research/project-vend-1)).
- Claude Plays Pokémon (Twitch, from February 2025): Claude 3.7 Sonnet spent about 78 hours getting through Mt. Moon
  ([Futurism](https://futurism.com/advanced-ai-stuck-pokemon),
  [TechCrunch](https://techcrunch.com/2025/02/25/anthropics-claude-ai-is-playing-pokemon-on-twitch-slowly)).
- Anthropic's IPO closed on 20 November 2026 at $83 a share, with gross proceeds of about $93.5 billion
  ([Anthropic](https://www.anthropic.com/news/ipo-close)).

```
src/build claude-opus-5-6          # the six pages, drawn by headless Chromium (src/claude/build.py)
./install claude-opus-5-6
omarchy theme set claude-opus-5-6
```

## Screensaver

![The Claude Opus 5.6 screensaver](../../docs/images/screensavers/claude-opus-5-6.png)

`screensaver.txt` is the big "Claude Opus 5.6" of the `1-opus-5-6` wallpaper redrawn as braille text art
(`src/asciiart.py`). `./install` copies it with the theme; once [extras/screensaver](../../extras/screensaver/README.md)
is set up, Omarchy's screensaver shows it with an animated effect (laser etch, matrix rain, VHS glitch and others).
Unlike the model, it is available now.

## Credits and licences

All six wallpapers are made here (`src/claude/build.py` + `page.css`, the type is Adwaita Sans and JetBrains Mono,
both shipped with Omarchy) and are [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) by CompilingThings.
"Anthropic", "Claude", "Opus", "Sonnet", "Haiku", "Fable", "Mythos" and "Pokémon" are named here only to say who and
what the parody is about.
