"""Generate the ATSAMD21G18A GPIO header. No Arduino headers or pin numbers.

Pin is PAxx or PBxx. GPIO_<Name> follows the SAMD PIN_Pxx numbering.
Use the generated _PORT, _BIT and _MASK for PORT->Group[] access.
Optional fields use NONE when blank or '-'. Values are metadata, not PMUX
register values. Compare explicitly with the BOARD_GPIO_* constants.
ActiveLevel describes the asserted level, independently of Default.
OutputType and Comment are documentation only.
Pin=TODO emits metadata only. BOARD_GPIO_FOREACH(X) visits assigned pins only.
"""
import argparse
import csv
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
# Pin set from CMSIS-Atmel samd21/include/pio/samd21g18a.h (48-pin package).
PINS = {"A": set(range(26)) | {27, 28, 30, 31}, "B": {2, 3, 8, 9, 10, 11, 22, 23}}
# Each field has a distinct namespace. Keep these values independent of Arduino.
OPTIONS = {
    "Function": "NONE GPIO ADC DAC PWM PTC I2C SPI UART EIC A B C D E F G H",
    "Direction": "NONE INPUT OUTPUT BIDIR",
    "Pull": "NONE UP DOWN",
    "Interrupt": "NONE RISING FALLING CHANGE HIGH LOW",
    "Default": "LOW HIGH HIZ NONE",
    "DriveStrength": "NORMAL STRONG NONE",
    "InputEnable": "FALSE TRUE NONE",
    "ActiveLevel": "LOW HIGH NONE",
}
FIELDS = ["Pin", "Name", *OPTIONS, "OutputType", "Comment"]
ALIASES = {
    "InputEnable": {"0": "FALSE", "1": "TRUE", "OFF": "FALSE", "ON": "TRUE",
                    "DISABLE": "FALSE", "ENABLE": "TRUE"},
    "Default": {"0": "LOW", "1": "HIGH"},
    "ActiveLevel": {"0": "LOW", "1": "HIGH"},
    "Direction": {"IN": "INPUT", "OUT": "OUTPUT"},
    "Interrupt": {"BOTH": "CHANGE"},
}


def suffix(field):
    return re.sub(r"(?<!^)([A-Z])", r"_\1", field).upper()


def read_rows(source):
    with source.open(encoding="utf-8-sig", newline="") as stream:
        reader = csv.reader(stream, skipinitialspace=True, strict=True)
        header = None
        try:
            for row in reader:
                row = [value.strip() for value in row]
                if not row or (len(row) == 1 and not row[0]) or row[0].startswith("#"):
                    continue
                if not header:
                    # OutputType may follow Direction or precede the final Comment.
                    if row not in (FIELDS, FIELDS[:4] + ["OutputType"] + FIELDS[4:-2] + ["Comment"]):
                        raise ValueError("expected header: " + ", ".join(FIELDS))
                    header = row
                    continue
                if len(row) == len(FIELDS) - 1:
                    row.append("")  # Comment may be omitted.
                if len(row) != len(FIELDS):
                    raise ValueError(f"expected {len(FIELDS)} columns, got {len(row)}")
                yield reader.line_num, dict(zip(header, row))
            if not header:
                raise ValueError("missing CSV header")
        except (csv.Error, ValueError) as exc:
            raise ValueError(f"{source}:{reader.line_num}: {exc}") from exc


def render(source):
    lines = [
        "// Generated from boardGPIO.csv. Edit the CSV, not this file.",
        "// GPIO_<Name> = 32 * port + bit. Use _PORT and _MASK for SAMD21 registers.",
        "// Compare optional settings with the named constants below, including NONE.",
        "#pragma once", "",
    ]
    for field, choices in OPTIONS.items():
        for index, choice in enumerate(choices.split()):
            lines.append(f"#define BOARD_GPIO_{suffix(field)}_{choice} {index}U")
        lines.append("")

    used_pins, used_macros, names = {}, {}, []
    for number, row in read_rows(source):
        where = f"{source}:{number}:"
        pin = row["Pin"].upper()
        if not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", row["Name"]):
            raise ValueError(f"{where} invalid Name {row['Name']!r}")
        name = "GPIO_" + row["Name"]
        values = {}
        if pin == "TODO":
            print(f"{where} warning: {name} has no pin yet (metadata only)", file=sys.stderr)
        else:
            match = re.fullmatch(r"P([AB])([0-9]{1,2})", pin)
            if not match or int(match[2]) not in PINS[match[1]]:
                raise ValueError(f"{where} invalid ATSAMD21G18A pin {pin!r}, expected PAxx or PBxx")
            port, bit = int(match[1] == "B"), int(match[2])
            index = 32 * port + bit
            if index in used_pins:
                raise ValueError(f"{where} duplicate pin {pin} (line {used_pins[index]})")
            used_pins[index] = number
            names.append(name)
            pin = f"P{match[1]}{bit:02}"
            values = {"": f"{index}U", "_PORT": f"{port}U", "_BIT": f"{bit}U",
                      "_MASK": f"(1UL << {bit}U)"}
        for field, choices in OPTIONS.items():
            value = row[field].upper()
            if value in ("", "-"):
                value = "NONE"
            value = ALIASES.get(field, {}).get(value, value)
            if value not in choices.split():
                raise ValueError(f"{where} invalid {field} {value!r}, expected {choices}")
            key = suffix(field)
            values["_" + key] = f"BOARD_GPIO_{key}_{value}"
        comment = row["Comment"]
        if row["OutputType"] not in ("", "-"):
            comment += f" [OutputType={row['OutputType']}]"
        comment = " ".join(comment.split()).replace("*/", "* /")
        lines.append(f"/* {pin} {comment} */")
        for ending, value in values.items():
            macro = name + ending
            if macro in used_macros:
                raise ValueError(f"{where} duplicate macro {macro} (line {used_macros[macro]})")
            used_macros[macro] = number
            lines.append(f"#define {macro} {value}")
        lines.append("")
    lines.append(f"#define BOARD_GPIO_COUNT {len(names)}U")
    lines.append("#define BOARD_GPIO_FOREACH(X)" + "".join(" \\\n    X(" + n + ")" for n in names))
    return ("\n".join(lines) + "\n").replace("\n", "\r\n").encode("utf-8")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path, nargs="?", default=ROOT / "src/BSP/boardGPIO.csv")
    parser.add_argument("output", type=Path, nargs="?", default=ROOT / "build/generated/boardGPIO.h")
    args = parser.parse_args()
    try:
        if args.source.resolve() == args.output.resolve():
            raise ValueError("source and output must differ")
        content = render(args.source)
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_bytes(content)
    except (ValueError, OSError) as exc:
        parser.exit(1, f"{exc}\n")
    print(f"Generated {args.output}")


if __name__ == "__main__":
    main()
