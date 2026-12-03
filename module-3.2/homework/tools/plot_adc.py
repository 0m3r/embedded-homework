#!/usr/bin/env python3

import argparse
import html
import re
from pathlib import Path


def parse_log(path):
    rows = []
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        if "|" not in line:
            continue

        values = re.findall(r"-?\d+(?:\.\d+)?", line.split(":", 1)[-1])
        if len(values) == 4:
            raw, manual, calibrated, error = map(float, values)
            average = raw
        elif len(values) == 5:
            raw, average, manual, calibrated, error = map(float, values[:5])
        elif len(values) == 6:
            raw, manual, calibrated, error = map(float, values[:4])
            average = raw
        elif len(values) >= 7:
            raw, average, manual, calibrated, error = map(float, values[:5])
        else:
            continue

        if 0 <= raw <= 4095 and 0 <= average <= 4095:
            rows.append((raw, average, manual, calibrated, error))
    return rows


def scale(value, source_min, source_max, target_min, target_max):
    if source_max == source_min:
        return target_min
    ratio = (value - source_min) / (source_max - source_min)
    return target_min + ratio * (target_max - target_min)


def chart(svg, rows, top, height, title, getter, y_label, colors):
    left, right = 85, 965
    bottom = top + height
    y_values = [value for row in rows for value in getter(row)]
    y_min = min(0.0, min(y_values))
    y_max = max(y_values)
    if y_max == y_min:
        y_max = y_min + 1
    padding = (y_max - y_min) * 0.08
    y_min -= padding
    y_max += padding

    svg.append(
        f'<text x="{left}" y="{top - 12}" class="title">{html.escape(title)}</text>'
    )
    svg.append(
        f'<text x="20" y="{top + height / 2}" class="axis-label" '
        f'transform="rotate(-90 20 {top + height / 2})">{html.escape(y_label)}</text>'
    )

    for tick in range(6):
        raw = tick * 4095 / 5
        x = scale(raw, 0, 4095, left, right)
        svg.append(
            f'<line x1="{x:.1f}" y1="{top}" x2="{x:.1f}" y2="{bottom}" class="grid"/>'
        )
        svg.append(
            f'<text x="{x:.1f}" y="{bottom + 20}" class="tick" '
            f'text-anchor="middle">{raw:.0f}</text>'
        )

        y_value = y_min + tick * (y_max - y_min) / 5
        y = scale(y_value, y_min, y_max, bottom, top)
        svg.append(
            f'<line x1="{left}" y1="{y:.1f}" x2="{right}" y2="{y:.1f}" class="grid"/>'
        )
        svg.append(
            f'<text x="{left - 10}" y="{y + 4:.1f}" class="tick" '
            f'text-anchor="end">{y_value:.1f}</text>'
        )

    for row in rows:
        x = scale(row[1], 0, 4095, left, right)
        for value, color in zip(getter(row), colors):
            y = scale(value, y_min, y_max, bottom, top)
            svg.append(
                f'<circle cx="{x:.1f}" cy="{y:.1f}" r="1.8" fill="{color}" opacity="0.7"/>'
            )

    svg.append(
        f'<text x="{(left + right) / 2}" y="{bottom + 42}" '
        f'class="axis-label" text-anchor="middle">AVG8 ADC code</text>'
    )


def render(rows, title):
    svg = [
        '<svg xmlns="http://www.w3.org/2000/svg" width="1000" height="1020" '
        'viewBox="0 0 1000 1020">',
        "<style>",
        "text { font-family: sans-serif; fill: #202124; }",
        ".heading { font-size: 24px; font-weight: 700; }",
        ".title { font-size: 17px; font-weight: 600; }",
        ".tick { font-size: 11px; }",
        ".axis-label { font-size: 13px; }",
        ".grid { stroke: #d9dce1; stroke-width: 1; }",
        "</style>",
        '<rect width="100%" height="100%" fill="white"/>',
        f'<text x="500" y="32" class="heading" text-anchor="middle">'
        f'{html.escape(title)}</text>',
    ]

    chart(
        svg,
        rows,
        75,
        235,
        "Manual and calibrated voltage",
        lambda row: (row[2], row[3]),
        "Voltage, mV",
        ("#1565c0", "#ef6c00"),
    )
    chart(
        svg,
        rows,
        400,
        190,
        "Calibration residual",
        lambda row: (row[3] - row[2],),
        "CALI − MANUAL, mV",
        ("#6a1b9a",),
    )
    chart(
        svg,
        rows,
        680,
        190,
        "Relative error",
        lambda row: (row[4],),
        "Error, %",
        ("#c62828",),
    )

    svg.extend(
        [
            '<circle cx="690" cy="48" r="5" fill="#1565c0"/>',
            '<text x="702" y="52" class="axis-label">Manual</text>',
            '<circle cx="780" cy="48" r="5" fill="#ef6c00"/>',
            '<text x="792" y="52" class="axis-label">Calibrated</text>',
            "</svg>",
        ]
    )
    return "\n".join(svg)


def main():
    parser = argparse.ArgumentParser(
        description="Build ADC calibration SVG charts from a serial log."
    )
    parser.add_argument("log", type=Path)
    parser.add_argument("-o", "--output", type=Path, default=Path("adc-calibration.svg"))
    parser.add_argument("--title", default="ADC calibration")
    args = parser.parse_args()

    rows = parse_log(args.log)
    if not rows:
        raise SystemExit(f"No ADC table rows found in {args.log}")

    args.output.write_text(render(rows, args.title), encoding="utf-8")
    print(f"Saved {args.output} ({len(rows)} samples)")


if __name__ == "__main__":
    main()
