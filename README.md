# Christoph Cullmann's Layout

Layout with 34 keys based on Miryoku, using Night as base layer:

```
night
  b f l k q  p g o u .
  n s h t m  y c a e i
  x v j d z  ' w ; / ,
      ▲ r    □ ▼

□ = space
▲ = repeat key
▼ = alternate repeat key

SHAI:
  Alt: 34.36%
  Rol: 42.94%   (In/Out: 22.30% | 20.64%)
  One:  1.97%   (In/Out:  0.58% |  1.38%)
  Rtl: 44.90%   (In/Out: 22.88% | 22.02%)
  Red:  3.01%   (Bad:     0.09%)

  SFB: 0.58%
  SFS: 4.42%    (Red/Alt: 0.78% | 3.64%)

  LH/RH: 49.16% | 50.84%
```

https://www.valorance.org/night/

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

Corne

```zsh
repeat 2 qmk flash -kb crkbd/rev1 -km cullmann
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
