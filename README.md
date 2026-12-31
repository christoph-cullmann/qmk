# Christoph Cullmann's Layout

Layout with 34 keys based on Miryoku, using Finch as base layer:

```
Finch
  v l y w j  q f o , ;
  c r s t m  p n a i u
  z x g d k  b h ' . /
        ▲ ␣  e ▼

▲ = repeat key
▼ = alternate repeat key
```

https://reeve.garden/keyboards/keyboard/akl/2026/09/20/finch.html
https://akl.gg/#.gQC6MDFNMkNaQUdQTkVTSENEV0VTNUVFVkNCMFg

# How to use

This repository is a valid QMK external userspace as documented here:

 https://docs.qmk.fm/newbs_external_userspace

You need to have a locally setup QMK and use this repo as overlay:

```zsh
qmk config user.overlay_dir="/data/home/cullmann/data/qmk/userspace"
```

To compile the firmware for all keyboards in this userspace, use:

```zsh
qmk userspace-compile
```

To use my keymaps, one can do:

Ferris Sweep

```zsh
repeat 2 qmk flash -kb ferris/sweep -km cullmann
repeat 2 qmk flash -kb ferris/sweep -km cullmann -e CONVERT_TO=helios
```

Aurora Sweep

```zsh
repeat 2 qmk flash -kb splitkb/aurora/sweep/rev1 -km cullmann
```

Planck

```zsh
qmk flash -kb planck/rev6_drop -km cullmann
```

Fiðrildi

```zsh
qmk flash -kb fidrildi/v4 -km cullmann
```

# Foundation

Based on ideas and code from:

- https://github.com/manna-harbour/miryoku
- https://github.com/getreuer/qmk-keymap
- https://github.com/filterpaper/qmk_userspace
- https://github.com/malparty/shweep
- https://github.com/skychil/kombol
