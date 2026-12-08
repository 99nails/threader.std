#!/bin/bash
out=all_code.txt
: > "$out"

{
  find . -type f -name "CMakeLists.txt" -print0
  find . -type f -name "*.cmake" -print0
  find . -type f -name "*.h" -print0
  find . -type f -name "*.hpp" -print0
  find . -type f -name "*.cpp" -print0
} | sort -z -u | while IFS= read -r -d '' f; do
  printf '\n// ===== %s =====\n' "$f" >> "$out"
  cat "$f" >> "$out"
done

echo "Файлов собрано: $(grep -c '// =====' "$out")"
wc -c "$out"
