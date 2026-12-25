#!/usr/bin/env bash
# Is this app in line with the guide? Run it from the app's folder, before starting anything and before asking for a merge:
#   bash <guide>/templates/scripts/check-guide.sh [<guide folder>]      (update the guide's clone first)
# It compares the copied template files, and the guide commit written in docs/STATUS.md ("Guide: <commit>").
# Exit 1 if something is behind. What the app has or lacks: SYNC.md in the guide.
set -u
guide="${1:-$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)}"
behind=0
declare -A known
while IFS= read -r f; do known["$(basename "$f")"]="$f"; done \
    < <(find "$guide/templates" -type f \( -name '*.h' -o -name '*.cpp' -o -name '*.sh' -o -name '*.py' \) \
            ! -path '*/tests/*' ! -name StandaloneApp.cpp ! -name macos-sign.sh ! -name asan-build.sh)   # adapted to each app
while IFS= read -r f; do
    template="${known[$(basename "$f")]:-}"
    [ -n "$template" ] || continue
    if ! cmp -s "$f" "$template"; then echo "differs from the template: $f"; behind=1; fi
done < <(git ls-files --cached --others --exclude-standard | grep -E '\.(h|cpp|sh|py)$')

commit="$(grep -oE 'Guide: *[0-9a-f]{7,40}' docs/STATUS.md 2>/dev/null | tail -1 | grep -oE '[0-9a-f]{7,40}$')"
if [ -z "$commit" ]; then echo "docs/STATUS.md does not say which guide commit the app follows (\"Guide: <commit>\")"; behind=1
elif ! git -C "$guide" cat-file -e "$commit^{commit}" 2>/dev/null; then echo "guide commit $commit is not in $guide (old or shallow clone?)"; behind=1
else
    new="$(git -C "$guide" log --no-merges --format='  %h %ad %s' --date=short "$commit..HEAD")"
    if [ -n "$new" ]; then echo "new in the guide since $commit:"; echo "$new"; behind=1; fi
fi
[ "$behind" = 0 ] && echo "Common files and guide commit in line. The rest this script cannot see: go through the app's column in SYNC.md, against the code."
exit "$behind"
