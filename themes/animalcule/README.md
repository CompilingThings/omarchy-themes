# Animalcule

An Omarchy theme of the single cells and tiny animals that live in pond water, under the microscope and most of them
in dark-field light (lit from the side, so they glow on black): a volvox ball carrying its young colonies, a green
alga's string of clear cells with bushy tufts, bell animalcules on springy stalks, a colony of rotifers on a speck of
debris, a tardigrade and a hydra. "Animalcule" is the old word for them, from the first microscope users of the 1670s.
A near-black background, pale green-white text, the lime of the volvox as the accent, and the window border turning
from it into the blue of the hydra.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, the date the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-volvox` | A *Volvox aureus* colony (green algae) at 400x, dark field | 25 Jan 2015 | Massimo Brizzi, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Volvox_Aureus_400x.jpg) |
| `02-draparnaldia` | *Draparnaldia*, a green alga, at 100x, dark field and polarised light | 25 Apr 2019 | MarekMiś, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Draparnaldia.jpg) |
| `03-vorticella` | A colony of the ciliate *Vorticella*, green from the algae in its cells, at 100x, polarised light | 27 Aug 2019 | MarekMiś, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Wirczyki.jpg) |
| `04-rotifer-colony` | The colonial rotifer *Lacinularia* on a piece of detritus, at 25x, dark field | 27 Aug 2019 | MarekMiś, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Wrotki_kolonijne.jpg) |
| `05-tardigrade` | A tardigrade in dark field under polarised light | 19 Aug 2024 | Brandon Antonio Segura Torres & Priscilla Vieto Bonilla, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Tard%C3%ADgrado_campo_oscuro_con_luz_polarizada.jpg) |
| `06-hydra` | A hydra attached to a water-milfoil leaf, at 25x, dark field and polarised light | 29 Oct 2019 | MarekMiś, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Stu%C5%82bia.jpg) |

Facts on the labels come from each photo's Commons page; "a freshwater cousin of jellyfish" is the plain meaning of
hydra being a cnidarian, and "water bear" is the tardigrade's common name. The photos were entered in the Wiki Science
Competition (Italy 2017, Poland 2019, Argentina 2025).

The photos were chosen from the unused pond-life photos 4K or larger in Wikimedia Commons' microscopy competition
categories. Left out: two trumpet animalcules (*Stentor*, too soft at screen size), a testate amoeba (*Arcella*,
grain 3.7), a second hydra full of testes and a glowing stem-cell hydra (the same animal again). Volvox, green algae,
ciliates, rotifers, tardigrades and hydras are new to these themes (Pond Drop and Neon Pond show crustaceans, mites
and insect larvae). Grain at screen size (`src/grain.py`, Immerkaer sigma at 2560 x 1440): 0.3 to 1.8. The tardigrade
is set at half the screen's width, where it is sharp.

```
src/build animalcule        # the photos (~49 MB) download once into ~/.cache/omarchy-themes/animalcule
./install animalcule
omarchy theme set animalcule
```

## Screensaver

![The Animalcule screensaver](../../docs/images/screensavers/animalcule.png)

`screensaver.txt` is the `01-volvox` wallpaper redrawn as braille text art (`src/asciiart.py`), each dot in the nearest of
the theme's colours. `./install` copies it with the theme; once [extras/screensaver](../../extras/screensaver/README.md)
is set up, Omarchy's screensaver shows it with an animated effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/): free to use and change with credit, a link to the
  licence, and a note of changes (01 to 04 and 06).
- [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/): the same, and changed versions must keep the same
  licence (05, which keeps it).

Changes made to every photo: cropped to 16:9 round its middle and scaled to 3840 x 2160 (01, 04, 05 and 06 set whole
on black instead), and a label added in the bottom right corner.
