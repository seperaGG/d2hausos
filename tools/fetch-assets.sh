#!/bin/sh
# fetch-assets.sh DIR : download the proprietary build inputs (icons, Storm's key and palette, the data tables)
# from the d2hausos-assets repository into DIR, fresh on every build. The assets repository has one branch per game
# version (v1.00, v1.01, v1.02, v1.03, v1.04b; 1.04c, 1.05, 1.05b, 1.06 and 1.06b read the v1.04b assets: none of the files
# the 1.04c - 1.06b builds read differs;
# 1.07 reads v1.07: v1.04b's files plus its two new expansion icons, Game/rsrc/103.ico and DiabloII/rsrc/101.ico);
# BRANCH below defaults to the version this checkout builds, and D2_ASSETS_BRANCH names another one. DIR becomes a shallow copy of that
# branch's latest commit; a DIR that is already a copy (of any branch) is moved to it, nothing of the old branch left.
# D2_ASSETS_URL overrides the repository. The build reads DIR/<Module>/<section>/.
set -e
URL=${D2_ASSETS_URL:-https://github.com/seperaGG/d2hausos-assets.git}
BRANCH=${D2_ASSETS_BRANCH:-v1.07}
D=$1
[ -n "$D" ] || { echo "usage: fetch-assets.sh DIR" >&2; exit 2; }
if [ ! -d "$D/.git" ]; then
	rm -rf "$D"
	git init -q "$D"
fi
git -C "$D" fetch -q --depth 1 "$URL" "refs/heads/$BRANCH" || { echo "fetch-assets.sh: no branch $BRANCH in $URL" >&2; exit 1; }
git -C "$D" checkout -q -f -B "$BRANCH" FETCH_HEAD
git -C "$D" clean -q -f -d -x
echo "assets: branch $BRANCH, commit $(git -C "$D" log -1 --format='%h %cd' --date=short) from $URL" >&2
