# Stamen

An Omarchy theme of the parts of flowers that make and catch pollen, under the microscope: the curled stigma of one
sunflower floret, the pistil and stamens of columbine, black chokeberry and hawthorn, a yellow daylily anther shedding
pollen and a cherry blossom anther. A warm near-black background, cream text, the gold of the sunflower's pollen as
the accent, and the window border turning from it into the pink of the hawthorn anther.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, the date the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-sunflower` | Detail of a sunflower flower: one floret's stigma curling out of its anther tube | 26 Feb 2025 | Brandon Antonio Segura Torres & Priscilla Vieto Bonilla, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Detalle_flor_de_girasol.jpg) |
| `02-columbine` | Aquilegia vulgaris, pistil and stamen under the microscope | 22 Jun 2021 | Alexander Klepnev, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:%D0%90%D0%BA%D0%B2%D0%B8%D0%BB%D0%B5%D0%B3%D0%B8%D1%8F_%D0%BE%D0%B1%D1%8B%D0%BA%D0%BD%D0%BE%D0%B2%D0%B5%D0%BD%D0%BD%D0%B0%D1%8F.jpg) |
| `03-aronia` | Aronia melanocarpa (black chokeberry), pistil and stamen under the microscope | 22 Jun 2021 | Alexander Klepnev, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:%D0%90%D1%80%D0%BE%D0%BD%D0%B8%D1%8F_%D1%87%D0%B5%D1%80%D0%BD%D0%BE%D0%BF%D0%BB%D0%BE%D0%B4%D0%BD%D0%B0%D1%8F.tif) |
| `04-hawthorn` | Crataegus (hawthorn), pistil and stamen under the microscope | 22 Jun 2021 | Alexander Klepnev, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:%D0%91%D0%BE%D1%8F%D1%80%D1%8B%D1%88%D0%BD%D0%B8%D0%BA.tif) |
| `05-daylily` | A stamen of Hemerocallis lilioasphodelus (yellow daylily), x9 | 22 Jun 2021 | Alexander Klepnev, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:%D0%A2%D1%8B%D1%87%D0%B8%D0%BD%D0%BA%D0%B0_%D0%BB%D0%B8%D0%BB%D0%B5%D0%B9%D0%BD%D0%B8%D0%BA_%D0%B6%D0%B5%D0%BB%D1%82%D1%8B%D0%B9.jpg) |
| `06-cherry` | Anther of a cherry blossom | 16 May 2020 | Kirill Mikhaylyuk, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:MKA0011.jpg) |

Facts on the labels come from each photo's Commons page. The columbine, chokeberry, hawthorn and daylily photos are
one series by Alexander Klepnev, focus stacks on black. The hawthorn original is a 4708-pixel TIFF that Commons would
not serve to the build (HTTP 429, five tries 11 minutes apart), so the build uses Commons' own 3840 x 2560 JPEG
rendering of it, enough for a 4K screen as it is.

Stamens, pistils and their pollen are new to these themes (Compound Eye and Scale Wing have pollen only as dust on
insects). Grain at screen size (`src/grain.py`, Immerkaer sigma at 2560 x 1440): 0.15 to 1.05; for the daylily and
cherry, which are set whole on black, 0.80 and 0.40 on their originals. Columbine is cut to 16:9 round its middle
with a dark panel behind its label; chokeberry and hawthorn are set whole on black, left of centre, so the stamen on
the right keeps clear of the label; the daylily and cherry, both tall photos, are set whole on black (the cherry
without the empty black above its anther).

```
src/build stamen            # the photos (~175 MB) download once into ~/.cache/omarchy-themes/stamen
./install stamen
omarchy theme set stamen
```

## Screensaver

![The Stamen screensaver](../../docs/images/screensavers/stamen.png)

`screensaver.txt` is the sunflower stigma of the `01-sunflower` wallpaper redrawn as braille text art
(`src/asciiart.py`), each dot in the nearest of the theme's colours. `./install` copies it with the theme; once
[extras/screensaver](../../extras/screensaver/README.md) is set up, Omarchy's screensaver shows it with an animated
effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/): free to use and change with credit, a link to the
  licence, and a note of changes (02 to 06).
- [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/): the same, and changed versions must keep the same
  licence (01, which keeps it).

Changes made to every photo: cropped to 16:9 round its middle and scaled to 3840 x 2160 (03 to 06 set whole on black
instead), and a label added in the bottom right corner.
