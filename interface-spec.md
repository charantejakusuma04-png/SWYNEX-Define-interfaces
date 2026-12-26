# Interface specification: simulated sensor monitor

## Input (one CSV row per reading)
| Field | Type | Unit / format | Rule |
|---|---|---|---|
| sample_id | text | e.g. SAMPLE-0001 | not empty |
| timestamp | text | ISO 8601, UTC | not empty |
| sensor | text | voltage, current, temperature | must be one of these |
| value | number | V, A or °C by sensor | finite number |
| threshold | number | same unit as value | finite number |
| status | text | meaning not defined in source | not empty; not used for result |

Units are assumed: the data dictionary does not give them.

## Output (one row per reading)
| Field | Values |
|---|---|
| sample_id | copied from input ("" if the row cannot be split) |
| result | NORMAL, ALERT, INVALID |

## Function
`check_reading(line, &id)` returns the result for one CSV row.

1. Not exactly 6 fields, an empty field, unknown sensor or non-number: INVALID
2. value > threshold: ALERT
3. Otherwise (including equal): NORMAL

Missing values are never replaced.
