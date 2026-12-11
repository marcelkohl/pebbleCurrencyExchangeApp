[![Maintenance](https://img.shields.io/badge/Maintained%3F-sometimes-orange.svg)](#)
[![Generic badge](https://img.shields.io/badge/Status-revamped-orange.svg)](#)
[![GPLv3 license](https://img.shields.io/badge/License-GPLv3-blue.svg)](https://www.gnu.org/licenses/gpl-3.0.en.html)
[![Ask Me Anything !](https://img.shields.io/badge/Ask%20me-anything-1abc9c.svg)](https://github.com/marcelkohl)

# Currency Exchange for Pebble Watch
Currency Exchange is a Pebble app build using PebbleJS to easily keep track on currency exchange.

The app allows to add, remove and set the preferred currency so the user can compare all the currency together;

![Screenshot 01](https://github.com/marcelkohl/pebbleCurrencyExchangeApp/blob/master/package/aplite_0.png?raw=true)
![Screenshot 02](https://github.com/marcelkohl/pebbleCurrencyExchangeApp/blob/master/package/aplite_1.png?raw=true)
![Screenshot 03](https://github.com/marcelkohl/pebbleCurrencyExchangeApp/blob/master/package/aplite_2.png?raw=true)

## Requirement
Pebble Tool v5.0.12
SDK: v4.5

## Build
- Follow instructions on [developer.rebble.io/sdk/](https://developer.rebble.io/sdk/)

After dependencies and the Pebble SDK are installed, the Makefile wraps the usual commands.

```bash
make build       # compile build/pebbleCurrencyExchangeApp.pbw
make emulator    # compile and open the app in the emulator
make install     # install on a connected watch
make logs        # follow app logs
make kill        # close the emulator
```

`make emulator` uses the Pebble Time (`basalt`). The other models:

```bash
make emulator PLATFORM=aplite   # original Pebble
make emulator PLATFORM=chalk    # Pebble Time Round
make emulator PLATFORM=emery    # Pebble Time 2
make emulator PLATFORM=flint    # Pebble 2 Duo
make emulator PLATFORM=gabbro   # Pebble Round 2
```

`make help` lists the rest (`clean`, `rebuild`, `screenshot`, `wipe`, `size`).
