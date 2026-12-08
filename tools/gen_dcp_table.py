properties = []

def write_property(name, ranges):
    if ranges:
        properties.append((name, ranges))

current_property = None
ranges = []

with open("vendor/DerivedCoreProperties.txt", "r") as f:
    for line in f:
        line = line.split("#", 1)[0]
        if ";" not in line:
            continue

        point_range = line.split(";", 1)[0].strip()
        property_name = line.rsplit(";", 1)[-1].strip()

        if current_property is not None and property_name != current_property:
            write_property(current_property, ranges)
            ranges = []

        current_property = property_name

        if ".." in point_range:
            range_lo, range_hi = point_range.split("..", 1)
        else:
            range_lo = range_hi = point_range

        # DcpRange fields are start, then end
        ranges.append(f"{{0x{range_lo}, 0x{range_hi}}}")

if current_property is not None:
    write_property(current_property, ranges)

with open("src/dcp_table.h", "w") as out:
    out.write("""#ifndef DCP_TABLE_H
#define DCP_TABLE_H

#include "common.h"
#include "string.h"

typedef struct {
    uint32 start;
    uint32 end;
} DcpRange;

typedef struct {
    String name;
    size_t num_ranges;
    const DcpRange *ranges;
} DcpProperty;

""")

    for index, (name, _) in enumerate(properties):
        out.write(f'#define DCP_PROP_{name} S("{name}")\n');

    for index, (_, property_ranges) in enumerate(properties):
        out.write(f"static const DcpRange dcp_ranges_{index}[] = {{\n")
        for item in property_ranges:
            out.write(f"    {item},\n")
        out.write("};\n\n")

    out.write("private DcpProperty dcp_properties[] = {\n")
    for index, (name, property_ranges) in enumerate(properties):
        out.write(
            f'    {{S("{name}"), {len(property_ranges)}, dcp_ranges_{index}}},\n'
        )
    out.write("};\n\n#endif /* DCP_TABLE_H */\n")
