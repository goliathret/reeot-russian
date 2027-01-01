# Russian

Spider-Man: Edge of Time in Russian, for EdgeOfTimeRecomp's 2.0 update. Translated by **Genry**, **SerJar** and **CW**.

## Install

Put the folder `reeot_russian` from the [latest release](../../releases/latest) into the folder `mods` of the game, choose
Russian in **Options > Audio** and start the game again.

## Build

```sh
git submodule update --init --recursive
cmake -B build -G Ninja
cmake --build build
```

The mod is then in `build/mods/reeot_russian`.

## Help

Lines that say `cyka` are not translated yet. Look for `TODO` in [text](text), write the right text into the last column and
delete the note. Leave `\\BUTTONS\\`, `\n` and `%d` as they are.
