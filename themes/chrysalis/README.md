# Chrysalis

An Omarchy theme of five butterflies and a moth between caterpillar and wings: a commander's pupa patterned like a
dry leaf, a common baron's see-through case with the wing folded inside, a psyche's pupa nearly ready to open, a
monarch's jade chrysalis dotted with gold, a lemon emigrant's slung from a stem by a silk thread and a black
cutworm moth's on black. A deep leaf-black background, warm white text, monarch gold as the accent, and the window
border turning from it into chrysalis jade.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, the date the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-commander` | A pupa of the commander (Moduza procris) | 23 Dec 2023 | Anitava Roy, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:A_pupa_of_Moduza_procris_(Cramer,_1777)_-_Commander_WLB.jpg) |
| `02-common-baron` | A pupa of the common baron (Euthalia aconthea) | 28 Feb 2025 | Anitava Roy, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:A_pupa_of_Euthalia_aconthea_(Cramer,_1777)_-_Common_Baron_WLB.jpg) |
| `03-psyche` | A mature pupa of the psyche (Leptosia nina) | 19 Dec 2024 | Anitava Roy, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:A_Mature_pupa_of_Leptosia_nina_(Fabricius,_1793)_-_Psyche_WLB.jpg) |
| `04-monarch` | A monarch (Danaus plexippus) chrysalis | 18 Aug 2018 | Lorie Shaull, CC BY-SA 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Monarch_Chrysalis_(43207234835).jpg) |
| `05-lemon-emigrant` | A pupa of the lemon emigrant (Catopsilia pomona pomona) | 20 Nov 2023 | Ankit0908, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Pupa_of_Catopsilia_pomona_(Fabricius,_1775)_-_Lemon_Emigrant_ANK6635.jpg) |
| `06-black-cutworm` | A pupa of the black cutworm moth (Agrotis ipsilon), a crop pest | 6 Jun 2014 | USGS Bee Inventory and Monitoring Lab, U.S. public domain | [Commons](https://commons.wikimedia.org/wiki/File:Black_cutworm_pupae.jpg) |

Facts on the labels come from each photo's Commons page. Pupae are a new subject here (Clutch has the eggs). Grain
at screen size (`src/grain.py`, Immerkaer sigma at 2560 x 1440): 0.17 to 2.88; the highest, the monarch, is the fine
texture of its case, sharp at 1:1. The cutworm pupa is set whole on black, as photographed. Left out: a Baronet pupa
(too like the common baron) and a close-up of a monarch chrysalis's seam.

```
src/build chrysalis       # the photos (~88 MB) download once into ~/.cache/omarchy-themes/chrysalis
./install chrysalis
omarchy theme set chrysalis
```

## Screensaver

![The Chrysalis screensaver](../../docs/images/screensavers/chrysalis.png)

`screensaver.txt` is the psyche's pupa on its stem from the `03-psyche` wallpaper redrawn as braille text art
(`src/asciiart.py`), each dot in the nearest of the theme's colours. `./install` copies it with the theme; once
[extras/screensaver](../../extras/screensaver/README.md) is set up, Omarchy's screensaver shows it with an animated
effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/) and
  [CC BY-SA 2.0](https://creativecommons.org/licenses/by-sa/2.0/): free to use and change with credit, a link to the
  licence, and a note of changes, and changed versions must keep the same licence (01 to 05, which keep it).
- U.S. public domain: a work of the U.S. Geological Survey (06).

Changes made to every photo: cropped to 16:9 and scaled to 3840 x 2160 (06 set whole on a black field instead), and a
label added in the bottom right corner.
