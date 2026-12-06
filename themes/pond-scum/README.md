# Pond Scum

An Omarchy theme of freshwater algae under the microscope, the green stuff of ponds seen close up: Micrasterias, a
single green cell cut like a snowflake, crescent-moon Closterium glowing in polarised light, the spiral chloroplasts of
Spirogyra, a star-shaped Pediastrum colony with crystals shining in its cells, the red frogspawn alga Batrachospermum,
and blue-green algae carrying blue ciliates. A deep pond-green black background, pale green text, Spirogyra green as
the accent, and the window border turning from it into Microcystis yellow.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, the date the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-micrasterias` | Micrasterias papillifera, a desmid: one green cell in two mirror halves (scale bar painted out) | 16 Sep 2021 | Sándor Bancsó, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Bancs%C3%B3_2021_Fig_9-15_Micrasterias_papillifera.jpg) |
| `02-closterium` | Closterium, crescent-moon desmids, in polarised light | 2 Nov 2019 | Andrei Savitsky, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:%D0%92%D0%BE%D0%B4%D0%BE%D1%80%D0%BE%D1%81%D0%BB%D0%B8_Closterium_%D0%B2_%D0%BF%D0%BE%D0%BB%D1%8F%D1%80%D0%B8%D0%B7%D0%BE%D0%B2%D0%B0%D0%BD%D0%BD%D0%BE%D0%BC_%D1%81%D0%B2%D0%B5%D1%82%D0%B5.jpg) |
| `03-spirogyra` | Spirogyra filaments, the chloroplast of each cell wound into a spiral | 17 Sep 2015 | Wiedehopf20, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:The_freshwater_alga_Spirogyra.jpg) |
| `04-pediastrum` | A Pediastrum colony in polarised light, crystals visible inside the cells | 12 Dec 2019 | Andrei Savitsky, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:%D0%9A%D0%BE%D0%BB%D0%BE%D0%BD%D0%B8%D0%B0%D0%BB%D1%8C%D0%BD%D0%B0%D1%8F_%D0%B2%D0%BE%D0%B4%D0%BE%D1%80%D0%BE%D1%81%D0%BB%D1%8C_Pediastrum_%D0%B2_%D0%BF%D0%BE%D0%BB%D1%8F%D1%80%D0%B8%D0%B7%D0%BE%D0%B2%D0%B0%D0%BD%D0%BD%D0%BE%D0%BC_%D1%81%D0%B2%D0%B5%D1%82%D0%B5.jpg) |
| `05-frogspawn-alga` | Batrachospermum, the frogspawn alga, a red alga | 28 Mar 2019 | Misiek1962, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Batrachospermum_sp.jpg) |
| `06-blue-green` | Cyanobacteria: Dolichospermum (left) and Microcystis (right), Pseudovorticella ciliates (blue) on the Dolichospermum; dark field and polarised light, 25x | 29 Aug 2019 | MarekMiś, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Sinice.jpg) |

Facts on the labels come from each photo's Commons page. Algae are new to these themes (Animalcule has a Volvox and a
Draparnaldia; these are all other kinds). Grain at screen size (`src/grain.py`, Immerkaer sigma at 2560 x 1440): 0.15
to 2.28. Left out: a second Closterium, a phase-contrast Pediastrum and a close-up Spirogyra, all soft at screen
size. Micrasterias and Pediastrum are set whole on a field of their own background, a little smaller, to keep them
sharp.

```
src/build pond-scum       # the photos (~77 MB) download once into ~/.cache/omarchy-themes/pond-scum
./install pond-scum
omarchy theme set pond-scum
```

## Screensaver

![The Pond Scum screensaver](../../docs/images/screensavers/pond-scum.png)

`screensaver.txt` is the Pediastrum colony of the `04-pediastrum` wallpaper, crystals glowing in its cells, redrawn as braille text art
(`src/asciiart.py`), each dot in the nearest of the theme's colours. `./install` copies it with the theme; once
[extras/screensaver](../../extras/screensaver/README.md) is set up, Omarchy's screensaver shows it with an animated
effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/): free to use and change with credit, a link to the
  licence, and a note of changes (01, 02, 05, 06).
- [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/): the same, and changed versions must keep the same
  licence (03, 04, which keep it).

Changes made to every photo: cropped to 16:9 round its middle and scaled to 3840 x 2160 (01 and 04 set whole on a
plain field instead, and the scale bar of 01 painted over), and a label added in the bottom right corner.
