# Star Iron

An Omarchy theme of meteorites cut, polished and etched: four pallasites, olivine crystals set in nickel-iron from
where an asteroid's metal core met its rocky mantle (Tibet lit from behind, Imilac from the Atacama Desert, the rare
Hassi el Biod 2 and Admire under a microscope), and the crossing crystal bands of two iron meteorites, Seymchan and
Laguna Manantiales. A near-black iron background, cool steel-white text, olivine gold as the accent, and the window
border turning from it into etched steel blue.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, the date the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-tibet-pallasite` | A 133 g slice of the "Tibet" pallasite, lit from behind with white LEDs | 14 Aug 2022 | Steve Jurvetson, CC BY 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:%22Tibet%22_Pallasite_Meteorite_Macro_Zooms_(52286391947).jpg) |
| `02-imilac` | A slice of the Imilac pallasite, Atacama Desert, Chile | 7 Jun 2024 | Steve Jurvetson, CC BY 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Imilac_meteorite_slice_(53893615988).jpg) |
| `03-hassi-el-biod` | Hassi el Biod 2 (HeB 002), an ungrouped pallasite found in Algeria in 2021 | 14 Aug 2022 | Steve Jurvetson, CC BY 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Hassi_el_Biod_2_(HeB_002)_%E2%80%94_a_rare_ungrouped_pallasite_from_a_unique_parent_body_(52286211206).jpg) |
| `04-admire` | The Admire pallasite (found in Kansas, 1881) at 5x through a microscope | 4 Oct 2020 | Steve Jurvetson, CC BY 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Admire_Pallasite_Meteorite_%E2%80%94_5x_Macro_-5_(50867091783).jpg) |
| `05-seymchan` | A cut, polished and nitric-acid-etched slice of the Seymchan meteorite, 2.8 cm across its base | 22 Jan 2019 | James St. John, CC BY 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Seymchan_Meteorite_2.jpg) |
| `06-laguna-manantiales` | The Laguna Manantiales iron meteorite (Santa Cruz, Argentina, 1945), Widmanstätten pattern; Springfield Science Museum | 19 Dec 2012 | Daderot, CC0 | [Commons](https://commons.wikimedia.org/wiki/File:Laguna_Manantiales_iron_meteorite,_Santa_Cruz,_Argentina,_1945,_showing_Widmanstatten_pattern_-_Springfield_Science_Museum_-_Springfield,_MA_-_DSC03394.JPG) |

Facts on the labels come from each photo's Commons page. Meteorites are a new subject here. Grain at screen size
(`src/grain.py`, Immerkaer sigma at 2560 x 1440): 0.79 to 2.99; the highest, the Admire close-up and Hassi el Biod 2,
are crystal facets and metal flecks, sharp at 1:1. Left out: an etched Gibeon slice (grainy), the Esquel pallasite
(grainy at screen size), and a Muonionalusta end cut that went soft when cut closer to keep a finger out.

```
src/build star-iron       # the photos (~35 MB) download once into ~/.cache/omarchy-themes/star-iron
./install star-iron
omarchy theme set star-iron
```

## Screensaver

![The Star Iron screensaver](../../docs/images/screensavers/star-iron.png)

`screensaver.txt` is the metal web and olivine crystals of the `01-tibet-pallasite` wallpaper redrawn as braille text
art (`src/asciiart.py`), each dot in the nearest of the theme's colours. `./install` copies it with the theme; once
[extras/screensaver](../../extras/screensaver/README.md) is set up, Omarchy's screensaver shows it with an animated
effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- [CC BY 2.0](https://creativecommons.org/licenses/by/2.0/): free to use and change with credit, a link to the
  licence, and a note of changes (01 to 05).
- [CC0](https://creativecommons.org/publicdomain/zero/1.0/): no rights reserved (06).

Changes made to every photo: cropped to 16:9 and scaled to 3840 x 2160 (02 and 03 cut closer, inside the slice), and
a label added in the bottom right corner.
