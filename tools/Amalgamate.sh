#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")"

AMALGAMATE="./Amalgamate.exe"
OPTIONS=(-i "../src" -i "../src/core" -i "../src/plot3d/3rdparty/gl2ps" -w "*.cpp;*.h;*.hpp;*.c" -s)
OUT="../src-amalgamate"
MODULES="$OUT/modules"

mkdir -p "$MODULES"

run_amalgamate()
{
    local output
    if output=$("$AMALGAMATE" "${OPTIONS[@]}" "$1" "$2" 2>&1); then
        printf '%s\n' "$output"
    else
        printf '%s\n' "$output"
        # Amalgamate.exe returns 1 without an error when the output is unchanged.
        if [[ "$output" != *"No need to write - new file is identical"* ]]; then
            return 1
        fi
    fi
}

# Keep the first module dependency include and drop the repetitions created by
# remapping individual core headers during amalgamation.
deduplicate_include()
{
    local file="$1"
    local include_line="$2"

    awk -v include_line="$include_line" '
        $0 == include_line {
            if (seen++)
                next
        }
        { print }
    ' "$file" > "$file.tmp"
    mv "$file.tmp" "$file"
}

trim_trailing_blank_lines()
{
    local file="$1"

    awk '
        { lines[NR] = $0 }
        END {
            last = NR
            while (last > 0 && lines[last] ~ /^[[:space:]]*$/)
                --last
            for (i = 1; i <= last; ++i)
                print lines[i]
        }
    ' "$file" > "$file.tmp"
    mv "$file.tmp" "$file"
}

convert_to_crlf()
{
    local file="$1"

    awk '{ sub(/\r$/, ""); print $0 "\r" }' "$file" > "$file.tmp"
    mv "$file.tmp" "$file"
}

echo "Generating module amalgamations..."
run_amalgamate ./amalgamate/QWTAmalgamCore.h "$MODULES/QwtCore.h"
run_amalgamate ./amalgamate/QWTAmalgamPlot2D.h "$MODULES/QwtPlot2D.h"
run_amalgamate ./amalgamate/QWTAmalgamPlot3D.h "$MODULES/QwtPlot3D.h"

run_amalgamate ./amalgamate/QWTAmalgamCore.cpp "$MODULES/QwtCore.cpp"
run_amalgamate ./amalgamate/QWTAmalgamPlot2D.cpp "$MODULES/QwtPlot2D.cpp"
run_amalgamate ./amalgamate/QWTAmalgamPlot3D.cpp "$MODULES/QwtPlot3D.cpp"

deduplicate_include "$MODULES/QwtPlot2D.h" '#include "QwtCore.h"'
deduplicate_include "$MODULES/QwtPlot3D.h" '#include "QwtCore.h"'

echo "Generating full amalgamation from module files..."
run_amalgamate ./amalgamate/QWTAmalgamTemplate.h "$OUT/QwtPlot.h"
run_amalgamate ./amalgamate/QWTAmalgamTemplate.cpp "$OUT/QwtPlot.cpp"
deduplicate_include "$OUT/QwtPlot.cpp" '#include "QwtPlot.h"'

for file in \
    "$MODULES/QwtCore.h" "$MODULES/QwtCore.cpp" \
    "$MODULES/QwtPlot2D.h" "$MODULES/QwtPlot2D.cpp" \
    "$MODULES/QwtPlot3D.h" "$MODULES/QwtPlot3D.cpp" \
    "$OUT/QwtPlot.h" "$OUT/QwtPlot.cpp"
do
    trim_trailing_blank_lines "$file"
    convert_to_crlf "$file"
done

echo "Amalgamation complete."
