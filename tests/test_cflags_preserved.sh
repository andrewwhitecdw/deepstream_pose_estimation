#!/usr/bin/env bash
set -euo pipefail

# Verify that the aarch64 branch preserves environment CFLAGS while still
# injecting -DPLATFORM_TEGRA. TARGET_DEVICE is overridden so this test can
# run on any host.

TMPDIR=$(mktemp -d)
trap 'rm -rf "$TMPDIR"' EXIT

# Provide a fake pkg-config so variable expansion does not require host packages.
printf '#!/usr/bin/env bash\nexit 0\n' > "$TMPDIR/pkg-config"
chmod +x "$TMPDIR/pkg-config"
export PATH="$TMPDIR:$PATH"

output_default=$(make --no-print-directory TARGET_DEVICE=aarch64 --eval='__print_cflags: ; @echo CFLAGS=$(CFLAGS)' __print_cflags)
printf '%s\n' "$output_default" | grep -q -- "-DPLATFORM_TEGRA" || { echo "FAIL: default PLATFORM_TEGRA missing" >&2; exit 1; }

output=$(CFLAGS="-DUSER_TEST_FLAG" make --no-print-directory TARGET_DEVICE=aarch64 --eval='__print_cflags: ; @echo CFLAGS=$(CFLAGS)' __print_cflags)
printf '%s\n' "$output" | grep -q -- "-DUSER_TEST_FLAG" || { echo "FAIL: environment CFLAGS lost" >&2; exit 1; }
printf '%s\n' "$output" | grep -q -- "-DPLATFORM_TEGRA" || { echo "FAIL: PLATFORM_TEGRA missing with env CFLAGS" >&2; exit 1; }

echo "PASS: environment CFLAGS preserved on aarch64"
