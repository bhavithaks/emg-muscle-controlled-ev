# emg muscle-controlled electric vehicle

hardware prototype that reads muscle activity from a surface emg sensor, maps contraction levels to driving commands, and wirelessly drives a small dc-motor vehicle over 433 mhz rf. built as my final-year ece capstone at global academy of technology (2025–2026).

## how it works

1. **transmitter (wearable unit):** reads raw analog values from the emg sensor on `A0` of an arduino uno, averages 20 samples to smooth noise, maps the reading into movement commands (`0` = stop, `1` = forward, `2` = backward, `3` = left, `4` = right), and sends them over a 433 mhz rf transmitter (`pin 10`).
2. **receiver (vehicle unit):** an esp8266 (nodemcu) picks up the rf command on `D5` (`GPIO14`), drives the two dc motors through an l298n h-bridge (`D1–D4`), and logs each command over wi-fi via http.

## hardware used

* arduino uno (transmitter)
* nodemcu esp8266 (receiver + wi-fi logging)
* surface emg sensor module (3-electrode setup)
* 433 mhz rf transmitter & receiver pair
* l298n motor driver + 4-wheel dc motor chassis
* rechargeable li-ion battery packs

## repo layout

```text
├── src/
│   ├── emg_transmitter.ino
│   └── emg_receiver.ino
├── docs/
│   ├── prototype.png
│   └── block_diagram.png
└── README.md
```

## how to run

1. open `src/emg_transmitter.ino` in arduino ide, install the `RCSwitch` library, and upload to the **arduino uno**.
2. open `src/emg_receiver.ino`, update your wi-fi `ssid` and `password`, and upload to the **nodemcu esp8266**.
3. place the emg electrodes on the forearm, power up both units, and open serial monitor at `9600` baud to watch the averaged emg values and transmitted commands.

## prototype

![emg controlled ev prototype](docs/prototype.png)

## block diagram

![system block diagram](docs/block_diagram.png)

## publication

* submitted to the **6th ieee bangalore humanitarian technology conference (bhtc 2026)** — *paper id 227*.
