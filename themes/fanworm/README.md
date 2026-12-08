# Fanworm

An Omarchy theme of worms that live in tubes and catch their food with feathery plumes: two yellow Christmas tree
worms, a feather duster banded in violet and white, a red tube worm opening its fan on black, a Christmas tree worm
living in a brain coral, blue Christmas trees on a reef, and a banded feather duster in Hawaii. A deep reef-black
background, warm white text, Christmas-tree yellow as the accent, and the window border turning from it into
Christmas-tree blue.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, the date the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-yellow-christmas-tree` | Christmas tree worms (Spirobranchus giganteus), Anilao, Philippines | 25 Aug 2023 | Diego Delso, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Gusano_%C3%A1rbol_de_Navidad_(Spirobranchus_giganteus),_Anilao,_Filipinas,_2023-08-25,_DD_190-191_FS.jpg) |
| `02-feather-duster` | Feather duster worm (Sabellastarte spectabilis), Anilao, Philippines | 22 Aug 2023 | Diego Delso, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Gusano_plumero_tropical_(Sabellastarte_spectabilis),_Anilao,_Filipinas,_2023-08-22,_DD_244.jpg) |
| `03-red-serpula` | Red tube worm (Serpula vermicularis), Brest roadstead, France | uploaded 17 Jan 2012 | Olivier Dugornay (Ifremer), CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Serpule_(Serpula_vermicularis)_en_rade_de_Brest_(Ifremer_00555-66731_-_43636).jpg) |
| `04-on-brain-coral` | Christmas tree worm (Spirobranchus giganteus) on a symmetrical brain coral, San Pedro, Belize | 17 Dec 2025 | Diego Delso, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Gusano_%C3%A1rbol_de_Navidad_(Spirobranchus_giganteus),_San_Pedro,_Belice,_2025-12-17,_DD_102.jpg) |
| `05-blue-christmas-trees` | Christmas tree worms (Spirobranchus giganteus), Coral Alley, Pulau Bohayan, Sabah, Malaysia | 4 Feb 2010 | Bernard Dupont, CC BY-SA 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Christmas_Tree_Worms_(Spirobranchus_giganteus)_-_Coral_Alley,_Pulau_Bohayan,_Sabah,_Malaysia.jpg) |
| `06-hawaii-feather-duster` | Feather duster worm, Kewalo, Hawaii | 10 Jan 2014 | Narrissa Spies, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Feather_duster_worm_hawaii.JPG) |

Facts on the labels come from each photo's Commons page; 03's page gives only its upload date, so its label says
so. Tube worms are a new subject here (no other theme has polychaete worms). Grain at screen size (`src/grain.py`,
Immerkaer sigma at 2560 x 1440): 0.45 to 2.30. Left out: more of the same red Serpula series and duller feather dusters.

```
src/build fanworm       # the photos (~36 MB) download once into ~/.cache/omarchy-themes/fanworm
./install fanworm
omarchy theme set fanworm
```

## Screensaver

![The Fanworm screensaver](../../docs/images/screensavers/fanworm.png)

`screensaver.txt` is the red tube worm of the `03-red-serpula` wallpaper redrawn as braille text art
(`src/asciiart.py`), each dot in the nearest of the theme's colours. `./install` copies it with the theme; once
[extras/screensaver](../../extras/screensaver/README.md) is set up, Omarchy's screensaver shows it with an animated
effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/) and
  [CC BY-SA 2.0](https://creativecommons.org/licenses/by-sa/2.0/): free to use and change with credit, a link to the
  licence, and a note of changes, and changed versions must keep the same licence (01, 02, 04, 05, 06, which keep it).
- [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/): free to use and change with credit, a link to the licence,
  and a note of changes (03).

Changes made to every photo: cropped to 16:9 and scaled to 3840 x 2160, and a label added in the bottom right corner.
