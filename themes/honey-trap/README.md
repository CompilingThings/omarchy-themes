# Honey Trap

An Omarchy theme of carnivorous plants up close: the red tentacles of round-leaved sundews, each tipped with a drop of
glue that holds an insect fast, a sundew leaf ringed by glassy hairs, Venus flytraps open and waiting, ants inside
one, and the red-veined mouth of a white pitcher plant. A deep bog-black background, warm white text, sundew red as
the accent, and the window border turning from it into flytrap green.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, the date the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-round-leaved-sundew` | Round-leaved sundew (Drosera rotundifolia), Finland | 5 Jul 2023 | Tero Karppinen, CC BY 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:-Drosera_rotundifolia_15_20230705-A7201912JPG-_(53024499878).jpg) |
| `02-dewy-tentacles` | Round-leaved sundew in the Tourbière de la Taphanel, Cantal, France | 27 Jul 2013 | Bernard Dupont, CC BY-SA 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Round-leaved_Sundew_(Drosera_rotundifolia)_close-up_(9410374944).jpg) |
| `03-glass-hairs` | A sundew leaf under high magnification (its page guesses Drosera scorpioides) | 29 Jan 2014 | incidencematrix, CC BY 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Drosera_Tentacles_(12283186674).jpg) |
| `04-venus-flytrap` | Venus flytraps (Dionaea muscipula), botanic garden of the Ruhr University, Bochum | 10 Sep 2017 | Björn S., CC BY-SA 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Ruhr-Uni_Bochum_10.09.2017_Venus_flytrap_-_Dionaea_muscipula_(23786172198).jpg) |
| `05-flytrap-and-ants` | Ants in a Venus flytrap, Green Swamp Preserve, Supply, North Carolina | 29 Apr 2023 | Judy Gallagher, CC BY 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Venus_Flytrap_with_Ant_-_Dionaea_muscipula,_Green_Swamp_Preserve,_Supply,_North_Carolina,_April_29,_2023_(53260015480).jpg) |
| `06-white-pitcher` | A pitcher of Sarracenia leucophylla, Jardin botanique Jean-Marie Pelt, Villers-lès-Nancy, France | 28 Jan 2026 | Benjamin Didier, CC0 | [Commons](https://commons.wikimedia.org/wiki/File:Sarracenia-leucophylla_2026-01-28.png) |

Facts on the labels come from each photo's Commons page; the date of 05 is the one in its title (its date field says
2021, which its 2023 upload does not fit). Carnivorous plants are a new subject here. Grain at screen size
(`src/grain.py`, Immerkaer sigma at 2560 x 1440): 0.49 to 3.37; the highest, the pitcher, is its fine red veins,
sharp at 1:1. Left out: a hanging dew drop (too like 01) and a Nepenthes pitcher on a plain white wall.

```
src/build honey-trap       # the photos (~49 MB) download once into ~/.cache/omarchy-themes/honey-trap
./install honey-trap
omarchy theme set honey-trap
```

## Screensaver

![The Honey Trap screensaver](../../docs/images/screensavers/honey-trap.png)

`screensaver.txt` is the veined mouth of the `06-white-pitcher` wallpaper redrawn as braille text art
(`src/asciiart.py`), each dot in the nearest of the theme's colours. `./install` copies it with the theme; once
[extras/screensaver](../../extras/screensaver/README.md) is set up, Omarchy's screensaver shows it with an animated
effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- [CC BY 2.0](https://creativecommons.org/licenses/by/2.0/): free to use and change with credit, a link to the
  licence, and a note of changes (01, 03, 05).
- [CC BY-SA 2.0](https://creativecommons.org/licenses/by-sa/2.0/): the same, and changed versions must keep the same
  licence (02, 04, which keep it).
- [CC0](https://creativecommons.org/publicdomain/zero/1.0/): no rights reserved (06).

Changes made to every photo: cropped to 16:9 and scaled to 3840 x 2160, and a label added in the bottom right corner.
