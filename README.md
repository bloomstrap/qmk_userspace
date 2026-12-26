# QMK Keymaps

My keymap for the Ferris Sweep. It uses my own layout, **Beryl**, which is based on
[Zak](https://codeberg.org/zakkkk)'s Sunstone.

## Setup
Needs [QMK](https://docs.qmk.fm/newbs_getting_started).

```sh
# Clone the userspace
git clone --recurse-submodules https://github.com/bloomstrap/qmk_userspace.git

# Configure QMK to use external userspace
qmk config user.overlay_dir="$(realpath qmk_userspace)"

# Compile for Ferris Sweep
qmk compile -kb ferris/sweep -km jasmine

# Flash to keyboard (enter bootloader mode first)
qmk flash -kb ferris/sweep -km jasmine
```

## Beryl

```
BASE                     SYM
k l d b v  j . u o y     ; ) ( , %  < > $ ' =
h r t @ g  m n i a s     : - / @ +  \ { } " .
' q p c w  , f ? x z     ! # ` * ~  _ [ ] | &
      space  e                hold  space

MAGIC (@ repeats, except)
ip m. nf rl              a-z 0-9    " = "
ui ys 'v                 space ! =  "= "
                         & |        again + space
                         "          ", "
                         )          " {"
b c g v w                ] }        ;
nothing                  ( [ {      close, @ steps in
, . ? nothing            , % + * ~  nothing

ADAPTIVE (after: these swap)
a: e y                   *: , {
h: a r                   !: ( {
n: h .    n: r ,         (: ! }
u: f t                   ': " ~
                         ": ' &

COMBOS (off on SYM)
p c  delete word         f ?  escape
q p  tab                 ? x  enter
r t  xmonad prefix       i a  wezterm prefix
' q  @                   x z  ^
c f  caps word
```

Swaps end after a second and skip capitals. Rules live in `beryl.c`.

## References
- [mana2](https://codeberg.org/zakkkk/mana2): layout analyzer, used to make Beryl
- [akl.gg](https://akl.gg): alternative keyboard layouts
- [Precondition](https://precondition.github.io/home-row-mods): home row mods
- [Pascal Getreuer](https://getreuer.info/posts/keyboards/index.html): QMK features, Sentence Case
