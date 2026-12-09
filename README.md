# How to implement `etudiant.c`

This guide explains how to write the student-facing formatters. Include
`school.h` for `DB_PATH`, `MAX_LINE`, `MAX_COLS`, `split_csv_row`, and the
function declarations shared with the UI.

## 1. Format notes and absences

Implement `etudiant_format_summary(etudiant_id, out_buf, buf_size)`:

1. Set `out_buf[0]` to the null terminator so the output starts empty.
2. Open `DB_PATH` for reading. If it fails, write a clear error message into
   the output buffer and return.
3. Add a fixed-width table header with `snprintf`; track how many bytes have
   been written using an offset.
4. Scan the file, skipping its CSV header. For each `NOTE` row whose student
   ID in column 1 matches, append a row containing module ID and grade.
5. Rewind the same file and scan again for matching `ABSENCE` rows. Append
   module, date/time, hours, and a human-readable justified value (`Oui` or
   `Non`).
6. Before each append, ensure the offset is still inside `buf_size`; use
   `snprintf` with the remaining capacity.
7. Close the file.

The formatter places notes and absences in one text table; the GTK view can
then parse and display the formatted columns.

For a matching note, the code prints the module and grade into fixed-width
columns:

```c
if (strcmp(cols[0], "NOTE") == 0 &&
    strcmp(cols[1], etudiant_id) == 0) {
    offset += snprintf(out_buf + offset, buf_size - offset,
                       "%-6.6s | %-5.5s | %-16.16s | %-5.5s | %-9.9s\r\n",
                       cols[2], cols[3], "-", "-", "-");
}
```

## 2. Format study recommendations

Implement `etudiant_format_recommendations(etudiant_id, out_buf, buf_size)`:

1. Clear the output, open the CSV, and report a database-open error if needed.
2. Write the table header and initialize a total absence-hours counter.
3. Scan data rows once, skipping the CSV header.
4. For a matching `NOTE`, parse column 3 with `atof`. If it is below 10,
   append an urgent review recommendation. If it is at least 10 but below 12,
   append a practice/reinforcement recommendation. Do not add a note
   recommendation for grades of 12 or higher.
5. For a matching `ABSENCE`, add its hours from column 4 to the total.
6. After the scan, if total absence hours are at least 4, append one attendance
   recommendation.
7. Check remaining output capacity for every append and close the file.

The note thresholds are implemented by parsing the CSV value and branching:

```c
double note = atof(cols[3]);
if (note < 10.0) {
    offset += snprintf(out_buf + offset, buf_size - offset,
                       "%-6.6s | %-6.2f | Urgent: review core lessons and exercises\r\n",
                       cols[2], note);
} else if (note < 12.0) {
    offset += snprintf(out_buf + offset, buf_size - offset,
                       "%-6.6s | %-6.2f | Reinforce: practice past exams and labs\r\n",
                       cols[2], note);
}
```

Use the shared `split_csv_row` helper for each line. It edits the line in
place, so do not expect the original comma-separated line to remain intact
after parsing.
