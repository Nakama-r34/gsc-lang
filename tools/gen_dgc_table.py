categories = []

def write_category(name, ranges):
    if ranges:
        categories.append((name, ranges))

current_category = None
ranges = []

with open("vendor/DerivedGeneralCategory.txt", "r") as f:
    for line in f:
        line = line.split("#", 1)[0]
        if ";" not in line:
            continue

        point_range = line.split(";", 1)[0].strip()
        category_name = line.rsplit(";", 1)[-1].strip()

        if current_category is not None and category_name != current_category:
            write_category(current_category, ranges)
            ranges = []

        current_category = category_name

        if ".." in point_range:
            range_lo, range_hi = point_range.split("..", 1)
        else:
            range_lo = range_hi = point_range

        # DgcRange fields are start, then end
        ranges.append(f"{{0x{range_lo}, 0x{range_hi}}}")

if current_category is not None:
    write_category(current_category, ranges)

with open("src/dgc_table.h", "w") as out:
    out.write("""#ifndef DGC_TABLE_H
#define DGC_TABLE_H

#include "common.h"
#include "string.h"

typedef struct {
    uint32 start;
    uint32 end;
} DgcRange;

typedef struct {
    String name;
    size_t num_ranges;
    const DgcRange *ranges;
} DgcCategory;

""")

    for index, (name, _) in enumerate(categories):
        out.write(f'#define DGC_PROP_{name} S("{name}")\n');

    for index, (_, category_ranges) in enumerate(categories):
        out.write(f"static const DgcRange dgc_ranges_{index}[] = {{\n")
        for item in category_ranges:
            out.write(f"    {item},\n")
        out.write("};\n\n")

    out.write("private DgcCategory dgc_categories[] = {\n")
    for index, (name, category_ranges) in enumerate(categories):
        out.write(
            f'    {{S("{name}"), {len(category_ranges)}, dgc_ranges_{index}}},\n'
        )
    out.write("};\n\n#endif /* DGC_TABLE_H */\n")
