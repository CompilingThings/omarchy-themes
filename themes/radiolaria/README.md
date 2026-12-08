# Radiolaria

An Omarchy theme of radiolarians under the microscope: single cells of the ocean plankton that build skeletons of
glass. A disc of rings and spines, a spiked star, a sphere with two long curved horns, a lantern, a cross and a
sphere on a spine, all fossils from Barbados sediment, lit white on black. A pure black background, cool white text,
glass blue as the accent, and the window border turning from it into a pale violet.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, the date the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-spiral-disc` | Stylodictya clavata, 250x, Barbados sediment, Middle Eocene to Oligocene | 21 Apr 2017 | Picturepest, CC BY 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Stylodicta_clavata_-_Radiolarian_(35523791595).jpg) |
| `02-spiked-star` | Dorataspida sp., about 32-35 million years old | 23 Jul 2017 | Andreas Drews, CC BY 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Radiolarian_-_Dorataspida_sp.jpg) |
| `03-horned-sphere` | Stylosphaera flexuosa, 250x, Barbados, about 32-35 million years old | 1 Apr 2018 | Picturepest, CC BY 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Radiolarian_Stylosphaera_flexuosa.jpg) |
| `04-lantern` | Podocyrtis papalis, 400x, Barbados, about 32-35 million years old | 24 Jul 2017 | Picturepest, CC BY 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Podocyrtis_papalis_-_Radiolarian_(36721107223).jpg) |
| `05-cross` | Hiastriatum quaternarium, 250x, Barbados, about 32-35 million years old | 20 Apr 2017 | Picturepest, CC BY 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Hiastriatum_quaternarium_Ehrenberg_-_Radiolarian_(34470658441).jpg) |
| `06-sphere-on-a-spine` | Stylosphaera coronata laevis, 400x, Barbados sediment | 29 Sep 2016 | Picturepest, CC BY 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Stylosphaera_coronata_laevis,_Ehrenberg_1873_-_Radiolarian_-_400x_(30333222325).jpg) |

Facts on the labels come from each photo's Commons page (magnification, site, age; each page explains that
radiolarians are single cells with mineral skeletons). The photos are bright-field negatives, stacked. Radiolarians
are a new subject here: Glass House has diatoms and two foraminifera, no radiolarians. Each photo is set whole on
black, cropped to its subject first. Grain at screen size (`src/grain.py`, Immerkaer sigma at 2560 x 1440): 0.12 to
0.51 on the measured ones (03's flat black background gives no number). Left out: Haeckel's drawings (drawings, not
photos) and an SEM sphere on white.

```
src/build radiolaria       # the photos (~15 MB) download once into ~/.cache/omarchy-themes/radiolaria
./install radiolaria
omarchy theme set radiolaria
```

## Screensaver

![The Radiolaria screensaver](../../docs/images/screensavers/radiolaria.png)

`screensaver.txt` is the spiral disc of the `01-spiral-disc` wallpaper redrawn as braille text art (`src/asciiart.py`),
each dot in the nearest of the theme's colours. `./install` copies it with the theme; once
[extras/screensaver](../../extras/screensaver/README.md) is set up, Omarchy's screensaver shows it with an animated
effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- [CC BY 2.0](https://creativecommons.org/licenses/by/2.0/): free to use and change with credit, a link to the
  licence, and a note of changes (all six).

Changes made to every photo: cropped to its subject and set whole on a black 3840 x 2160 field (01 cut out of its
dim grey background), and a label added in the bottom right corner.
