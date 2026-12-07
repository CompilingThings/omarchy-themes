# Sea Slug

An Omarchy theme of sea slugs (nudibranchs) on coral reefs, photographed underwater by Diego Delso: Willan's
chromodoris, lavender with black lines; Anna's sea slug in sky blue, black and gold; Joshi's chromodoris crawling over
orange sponge; the variable neon slug, black with neon green lines; an ocellate phyllidia, black eyespots on orange; and
an elegant phyllidia, grey bumps tipped with yellow. A deep sea-blue black background, white text, phyllidia orange as
the accent, and the window border turning from it into Anna's sky blue.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, the date the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-willans-chromodoris` | Willan's chromodoris (Chromodoris willani), Anilao, Philippines | 24 Aug 2023 | Diego Delso, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Babosa_de_mar_(Chromodoris_willani),_Anilao,_Filipinas,_2023-08-24,_DD_33.jpg) |
| `02-annas-sea-slug` | Anna's magnificent sea slug (Chromodoris annae), Anilao, Philippines | 22 Aug 2023 | Diego Delso, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Babosa_de_mar_(Chromodoris_annae),_Anilao,_Filipinas,_2023-08-22,_DD_177.jpg) |
| `03-joshis-chromodoris` | Chromodoris joshi on orange sponge, Anilao, Philippines | 25 Aug 2023 | Diego Delso, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Babosa_de_mar_(Chromodoris_joshi),_Anilao,_Filipinas,_2023-08-25,_DD_112.jpg) |
| `04-neon-slug` | Variable neon slug (Nembrotha kubaryana), Anilao, Philippines | 25 Aug 2023 | Diego Delso, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Babosa_de_mar_(Nembrotha_kubaryana),_Anilao,_Filipinas,_2023-08-25,_DD_220.jpg) |
| `05-ocellate-phyllidia` | Phyllidia ocellata, Zanzibar, Tanzania | 31 May 2024 | Diego Delso, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Babosa_de_mar_(Phyllidia_ocellata),_Zanz%C3%ADbar,_Tanzania,_2024-05-31,_DD_20.jpg) |
| `06-elegant-phyllidia` | Elegant phyllidia (Phyllidia elegans), Anilao, Philippines | 24 Aug 2023 | Diego Delso, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Babosa_de_mar_(Phyllidia_elegans),_Anilao,_Filipinas,_2023-08-24,_DD_25.jpg) |

Facts on the labels come from each photo's Commons page. Six different species, none of them in another theme here
(Deep Sea has jellyfish and comb jellies, not slugs). Grain at screen size (`src/grain.py`, Immerkaer sigma at
2560 x 1440): 0.69 to 2.55; the highest, Anna's sea slug, is the fine pattern of its skin (checked at 1:1). Left out:
two more Nembrotha species and Phyllidia coelestis, the set did not need them.

```
src/build sea-slug       # the photos (~60 MB) download once into ~/.cache/omarchy-themes/sea-slug
./install sea-slug
omarchy theme set sea-slug
```

## Screensaver

![The Sea Slug screensaver](../../docs/images/screensavers/sea-slug.png)

`screensaver.txt` is Anna's sea slug of the `02-annas-sea-slug` wallpaper redrawn as braille text art
(`src/asciiart.py`), each dot in the nearest of the theme's colours. `./install` copies it with the theme; once
[extras/screensaver](../../extras/screensaver/README.md) is set up, Omarchy's screensaver shows it with an animated
effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/): free to use and change with credit, a link to the
  licence, and a note of changes, and changed versions must keep the same licence (all six, which keep it).

Changes made to every photo: cropped to 16:9 and scaled to 3840 x 2160, and a label added in the bottom right corner.
