# SWYNEX Task 1: Define interfaces (simulated sensor monitor)

All data is synthetic. Rows starting with SYN- were created for testing.

## Workflow
data/practice-data.csv -> src/sensor_monitor.c -> output/results.csv

## Run (GCC)
    gcc -std=c99 -Wall -Wextra src/sensor_monitor.c -o monitor -lm
    ./monitor data/practice-data.csv > output/results.csv
    ./monitor tests/test-input.csv > output/test-log.txt

## Files
- interface-spec.md: inputs, outputs, units, rules
- tests/validation.csv: expected and observed results

## Assumptions
- Units are V, A and °C
- value equal to threshold is NORMAL
- status is not used to decide the result

## Limitations
- No real sensor or hardware
- Timestamp format and physical ranges are not checked
- Quoted CSV fields and lines over 254 characters are not supported
