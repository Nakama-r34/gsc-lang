out = open("src/dcp_table.h", "w")

out.write(
"""#ifndef DCP_TABLE_H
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
    DcpRange ranges[];
} DcpProperty;

private DcpProperty dcp_properties[] = {
""")

def write_property(name, ranges):
    if not ranges:
        return

    out.write(f'    {{"{name}", {len(ranges)}, {{')
    out.write(", ".join(ranges))
    out.write("}},\n")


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

out.write(
"""};

#endif DCP_TABLE_H
""")