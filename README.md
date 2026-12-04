# AnbarDar

A small warehouse simulator written in C++17. It reads commands from standard input and prints
the result of each command to standard output.

## Build and run

    make
    ./AnbarDar < tests/sample.in

    make test     # compares the output with tests/sample.out
    make clean

## Commands

| Command | Arguments |
| --- | --- |
| `create_bin` | `<bin_id> <capacity> <standard\|cold_storage\|dedicated>` |
| `receive_shipment` | `<id> BULK <product> <category> <quantity> <freshness> <decay_rate>` |
| `receive_shipment` | `<id> DIRECT <bin_id> <product> <category> <quantity> <freshness> <decay_rate>` |
| `tick` | `<units>` |
| `check_spoilage` | none |

Categories are `regular`, `organic` and `greenhouse`.

## Project structure

    src/Shipment.*   one shipment: freshness and decay rules
    src/Bin.*        one storage bin: capacity and placement rules
    src/Store.*      all bins, the waiting queue and the commands' logic
    src/main.cpp     reads and parses the input commands
    tests/           sample input and expected output
