# Sea Star

An Omarchy theme of starfish and their brittle-star cousins: a red knob sea star, a large basket star with its arms
coiled, the spiny skin of a common starfish up close, a young basket star holding on to a red sea fan, the spotted
arm of a Dalmatian sea star, and a common starfish on black. A deep sea-floor black background, warm white text,
starfish orange as the accent, and the window border turning from it into red knob crimson.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, the date the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-red-knob` | Red knob sea star (Protoreaster linckii), Zanzibar, Tanzania | 1 Jun 2024 | Diego Delso, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Estrella_de_mar_de_espinas_rojas_(Protoreaster_linckii),_Zanz%C3%ADbar,_Tanzania,_2024-06-01,_DD_06.jpg) |
| `02-basket-star` | Basket star (Astrocladus euryale), Dalgleish Bank off Knysna, South Africa | 2 Feb 2022 | Seascapeza, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Astrocladus_euryale_2.jpg) |
| `03-common-starfish` | Common starfish (Asterias rubens), top side up close | uploaded 18 Nov 2020 | Espen Rekdal, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Asterias_rubens_03_Espen_Rekdal.jpg) |
| `04-young-basket-star` | Juvenile basket star (Astrocladus euryale) on a palmate sea fan, Sterretjies Reef, False Bay, South Africa | 22 Dec 2019 | Peter Southwood, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Juvenile_basket_star_at_Sterretjies_Reef_PC220312.jpg) |
| `05-dalmatian-arm` | Dalmatian Linckia (Linckia multifora), Zanzibar, Tanzania | 31 May 2024 | Diego Delso, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Estrella_de_mar_florida_(Linckia_multifora),_Zanz%C3%ADbar,_Tanzania,_2024-05-31,_DD_46.jpg) |
| `06-five-arms` | Common starfish (Asterias rubens) on black | uploaded 18 Nov 2020 | Espen Rekdal, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Asterias_rubens_02_Espen_Rekdal.jpg) |

Facts on the labels come from each photo's Commons page; the two common starfish pages give no date taken, so their
labels give the upload date and say so. Sea stars are a new subject here (no other theme has echinoderm stars).
Grain at screen size (`src/grain.py`, Immerkaer sigma at 2560 x 1440): 0.08 to 2.43. Left out for grain above 2.5:
a blue sea star (3.04), a chocolate chip sea star (3.21), a crown-of-thorns (2.82) and a white brittle star (2.76).

```
src/build sea-star       # the photos (~37 MB) download once into ~/.cache/omarchy-themes/sea-star
./install sea-star
omarchy theme set sea-star
```

## Screensaver

![The Sea Star screensaver](../../docs/images/screensavers/sea-star.png)

`screensaver.txt` is the common starfish of the `06-five-arms` wallpaper redrawn as braille text art
(`src/asciiart.py`), each dot in the nearest of the theme's colours. `./install` copies it with the theme; once
[extras/screensaver](../../extras/screensaver/README.md) is set up, Omarchy's screensaver shows it with an animated
effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/): free to use and change with credit, a link to the
  licence, and a note of changes, and changed versions must keep the same licence (01, 02, 04, 05, which keep it).
- [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/): free to use and change with credit, a link to the licence,
  and a note of changes (03, 06).

Changes made to every photo: cropped to 16:9 and scaled to 3840 x 2160, and a label added in the bottom right corner.
