# Slime Mould

An Omarchy theme of slime moulds up close: the fruiting bodies of giant single cells that are neither plant, animal
nor fungus. A red Hemitrichia glossy as a lava lamp, a little forest of chocolate tube Stemonitis, rainbow-sheened
Lamproderma that grew under a snowbank, orange Trichia, the golden net of the pretzel slime mould, and Alwisia from
Tasmania in a coloured electron micrograph. A warm brown-black background, cream text, Trichia orange as the accent,
and the window border turning from it into the teal sheen of Lamproderma.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, the date the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-hemitrichia` | Just-emerged sporangia of a red Hemitrichia slime mould on see-through stalks, Adirondack BioBlitz | 1 Jul 2014 | USGS Bee Inventory and Monitoring Lab (Dejen Mengis), U.S. public domain | [Commons](https://commons.wikimedia.org/wiki/File:Hemitrichia,_Lava_Lamp_Slime_Mold_2014-07-01-12.21.16_ZS_PMax_(14367791348).jpg) |
| `02-stemonitis` | Stemonitis (chocolate tube slime mould) sporangia emerging from a rotting log, Adirondacks | 1 Jul 2014 | USGS Bee Inventory and Monitoring Lab (Sam Droege), U.S. public domain | [Commons](https://commons.wikimedia.org/wiki/File:Stemonitis_sp_2014-07-01-15.09.12_ZS_PMax.jpg) |
| `03-lamproderma` | Lamproderma splendens, fruiting bodies about 1 mm across that grew under a snowbank, Berchtesgaden National Park | 30 Apr 2024 | BlonBoah, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Lamproderma_splendens_aus_Berchtesgaden.jpg) |
| `04-trichia` | Trichia decipiens fruiting bodies on wood (Myxomycetes of Russia) | 2 Nov 2016 | Nikolay Kashpor, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Trichia_decipiens.Myxomycetes_of_Russia.jpg) |
| `05-pretzel` | Hemitrichia serpula, the pretzel slime mould | 8 Sep 2017 | Alexey Zakharinskij, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:%D0%A5%D0%B5%D0%BC%D0%B8%D1%82%D1%80%D0%B8%D1%85%D0%B8%D1%8F_%D0%B7%D0%BC%D0%B5%D0%B8%D0%BD%D0%B0%D1%8F.jpg) |
| `06-alwisia` | Alwisia lloydiae from Tasmania, scanning electron micrograph coloured by hand, 50x | 29 Apr 2014 | Дмитро Леонтьєв, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Alwisia_lloydiae-2.jpg) |

Facts on the labels come from each photo's Commons page. The first two are focus stacks by the USGS Bee Inventory and
Monitoring Lab, a work of the U.S. government and so in the public domain. Slime moulds are new to these themes
(Spore Garden, the mould and fungus theme, left one out because it is not a fungus). Grain at screen size
(`src/grain.py`, Immerkaer sigma at 2560 x 1440): 0.33 to 2.90. Left out: glowing dye crystals that are soft at
screen size, and a second Lamproderma. Alwisia, a tall picture, is set whole on a field of its own deep blue.

```
src/build slime-mould       # the photos (~66 MB) download once into ~/.cache/omarchy-themes/slime-mould
./install slime-mould
omarchy theme set slime-mould
```

## Screensaver

![The Slime Mould screensaver](../../docs/images/screensavers/slime-mould.png)

`screensaver.txt` is the row of glossy Hemitrichia heads of the `01-hemitrichia` wallpaper redrawn as braille text
art (`src/asciiart.py`), each dot in the nearest of the theme's colours. `./install` copies it with the theme; once
[extras/screensaver](../../extras/screensaver/README.md) is set up, Omarchy's screensaver shows it with an animated
effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- U.S. public domain: works of the U.S. Geological Survey (01, 02).
- [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/): free to use and change with credit, a link to the
  licence, and a note of changes (04, 05).
- [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/): the same, and changed versions must keep the same
  licence (03, 06, which keep it).

Changes made to every photo: cropped to 16:9 round its middle and scaled to 3840 x 2160 (06 set whole on blue
instead), and a label added in the bottom right corner.
