# Pincushion

An Omarchy theme of living sea urchins up close: a fire urchin with a pygmy cuttlefish resting on its stinging
spines, a long-spined sea urchin seen from above, a deep blue collector urchin set with orange spines, a flower urchin
covered in tiny flower-shaped pincers, a radiant sea urchin in red with rows of blue spots, and the five orange gonads
inside an opened red sea urchin. A deep sea-floor black background, cool white text, collector-urchin blue as the
accent, and the window border turning from it into fire-urchin orange.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, the date the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-fire-urchin` | Pygmy cuttlefish on a fire sea urchin (Asthenosoma varium) | 25 Jul 2010 | prilfish, CC BY 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Pygmy_Cuttlefish_on_Fire_Seaurchin.jpg) |
| `02-long-spined` | Long-spined sea urchin (Diadema setosum), Zanzibar, Tanzania | 1 Jun 2024 | Diego Delso, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Erizo_diadema_(Diadema_setosum),_Zanz%C3%ADbar,_Tanzania,_2024-06-01,_DD_153.jpg) |
| `03-collector-urchin` | Collector sea urchin (Tripneustes gratilla), Anilao, Philippines | 24 Aug 2023 | Diego Delso, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Erizo_de_mar_(Tripneustes_gratilla),_Anilao,_Filipinas,_2023-08-24,_DD_80.jpg) |
| `04-flower-urchin` | Flower urchin (Toxopneustes pileolus), Zanzibar, Tanzania | 1 Jun 2024 | Diego Delso, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Erizo_de_flor_(Toxopneustes_pileolus),_Zanz%C3%ADbar,_Tanzania,_2024-06-01,_DD_133.jpg) |
| `05-radiant-urchin` | Radiant sea urchin (Astropyga radiata), Philippines | 28 Feb 2014 | Q. Phia, CC BY 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Astropyga_radiata_Q_Phia.jpg) |
| `06-gonads` | Red sea urchin (Mesocentrotus franciscanus) opened at a seafood market, Redondo Beach, California | 15 Feb 2014 | Nandaro, CC BY-SA 3.0 | [Commons](https://commons.wikimedia.org/wiki/File:California_Sea_Urchin_02_(Redondo_Beach_CA_20140215-0173).JPG) |

Facts on the labels come from each photo's Commons page. Three are added in plain words: the orange ring in the
middle of the long-spined urchin is the ring round its vent (anal cone), a mark of Diadema setosum; the "flowers" of
the flower urchin are its venomous pincers (pedicellariae); and the orange parts of an opened sea urchin are its
gonads, which hold its eggs or sperm and are the part sold to eat as uni.

Urchins are in one other theme, [Urchin](../urchin/README.md), which shows only dried shells: the teeth, the bare
shell, the knobs the spines sit on and the plates at the top. Every animal here is alive (the red sea urchin of 06
had just been opened at the market), and none of the five species is in any other theme. The pygmy cuttlefish on
01 is a visitor; [Ink](../ink/README.md) has a common and a flamboyant cuttlefish, not this one.

Grain at screen size (`src/grain.py`, Immerkaer sigma at 2560 x 1440): 0.60 to 1.75. Left out to keep six: a banded
urchin (Echinothrix calamaris) from above and a green rock urchin (Paracentrotus lividus), both sharp.

```
src/build pincushion     # the photos (~43 MB) download once into ~/.cache/omarchy-themes/pincushion
./install pincushion
omarchy theme set pincushion
```

## Screensaver

![The Pincushion screensaver](../../docs/images/screensavers/pincushion.png)

`screensaver.txt` is the long-spined sea urchin of the `02-long-spined` wallpaper redrawn as braille text art
(`src/asciiart.py`): the five white lines across its top and the orange ring in the middle, each dot in the nearest of
the theme's colours. `./install` copies it with the theme; once [extras/screensaver](../../extras/screensaver/README.md)
is set up, Omarchy's screensaver shows it with an animated effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/): free to use and change with credit, a link to the
  licence, and a note of changes, and changed versions must keep the same licence (02, 03, 04, which keep it).
- [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/): the same terms (06, which keeps it).
- [CC BY 2.0](https://creativecommons.org/licenses/by/2.0/): free to use and change with credit, a link to the licence,
  and a note of changes (01, 05).

Changes made to every photo: cropped to 16:9 and scaled to 3840 x 2160, and a label added in the bottom right corner.
