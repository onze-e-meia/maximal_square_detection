# Maximal Square

---

## Objective

Find the largest contiguous square submatrix composed entirely of empty spaces in a binary matrix.

---

## Program Behavior

### Input
- **From arguments:** Read map files passed as arguments
- **From stdin:** If no arguments, read from standard input

### Output
- Print the map with the largest square filled using the "full" character
- Multiple maps: separate each output with a newline
- Errors: print `map error` to stderr and continue to next map

---

## Map Format

### First Line (Header)
```
<number_of_rows><empty_char><obstacle_char><full_char>
```

**Example:** `9_0X` means:
- 9 rows
- `_` = empty cell
- `0` = obstacle
- `X` = fill character

**Rules:**
- No spaces between values
- Must end with newline
- All three characters must be different
- No character can be a newline
- Number of rows must be > 0

### Following Lines (Map Data)
- Each line = one row of the map
- Contains only empty and obstacle characters
- All rows must have the same length
- At least one row with at least one cell
- Each row ends with newline

---

## Algorithm Requirements

**When multiple squares of the same size exist:**
1. Choose the one closest to the **top** of the map
2. If tied, choose the one most to the **left**

---

## Valid Map Rules

✅ **Valid if:**
- All rows have identical length
- At least one row with at least one cell
- Only contains declared empty/obstacle characters
- All three control characters are unique and printable
- Number of rows matches actual row count

❌ **Invalid if:**
- Row lengths differ
- Uses undeclared characters
- Empty/obstacle/full characters are identical
- Missing header information
- Character count mismatch

---

## Error Handling

**On invalid map:**
```bash
map error
```
Output to `stderr`, then continue to next map (if any).

---

## Tips

- The standard solution uses **dynamic programming** with O(rows × cols) complexity
- Space can be optimized to O(cols) by keeping only the previous row
- Process the map row-by-row as you read it for efficiency
- Track the position of the maximum square during computation

## Frequency-Based Approach

- https://arxiv.org/html/2503.18974
