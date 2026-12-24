#!/bin/sh
set -e
version=0.9.3-1
xft=60a25b78945ed6932635b3bb1899a517d31df7456e69867ffba27f89ff3976f5
kawkab=11c06f57dddefaf0166d74caaa072865ab6ff8d34076e7ec5d2c20edda145666
export DEBIAN_FRONTEND=noninteractive SOURCE_DATE_EPOCH=1767225600 LC_ALL=C.UTF-8
apt-get update -qq
apt-get install -y -qq --no-install-recommends gcc make pkg-config libc6-dev libx11-dev libxft-dev libxrender-dev libfribidi-dev libfontconfig-dev libfreetype-dev ncurses-bin xz-utils curl ca-certificates unzip >/dev/null
work=$(mktemp -d)
cd "$work"
curl -sSfLo xft.tar.xz https://xorg.freedesktop.org/archive/individual/lib/libXft-2.3.9.tar.xz
curl -sSfLo kawkab.zip https://github.com/aiaf/kawkab-mono/releases/download/v0.501/kawkab-mono-0.501.zip
printf '%s  xft.tar.xz\n%s  kawkab.zip\n' $xft $kawkab | sha256sum -c -
flags="-O2 -fstack-protector-strong -D_FORTIFY_SOURCE=2 -ffile-prefix-map=$work=."
mkdir xft st kawkab
tar xf xft.tar.xz -C xft --strip-components=1
(cd xft && ./configure --quiet --disable-shared --enable-static --prefix="$work/lib" CFLAGS="$flags" && make -s -C src && make -s -C src install && make -s install-data) >/dev/null
unzip -qj kawkab.zip '*.otf' '*/OFL.txt' -d kawkab
cp /src/*.c /src/*.h /src/Makefile /src/config.mk /src/st.info /src/LICENSE st/
cd st
sed 's/^static char \*font = .*/static char *font = "monospace:pixelsize=16:antialias=true";/' config.def.h > config.h
libs="$work/lib/lib/libXft.a -l:libXrender.a -l:libfribidi.a"
make -s st CFLAGS="-I$work/lib/include $flags" LIBS="$libs -lm -lrt -lutil -lX11 -lfontconfig -lfreetype" LDFLAGS="-s -Wl,-z,relro,-z,now"
out="$work/st-arabic"
mkdir -p "$out/terminfo/s" "$out/fonts" "$out/licenses"
cp st "$out/st-arabic"
tic -sx -o terminfo st.info 2>/dev/null
cp terminfo/s/st terminfo/s/st-256color "$out/terminfo/s/"
cp "$work"/kawkab/*.otf "$out/fonts/"
cp /src/release/st-arabic.desktop "$out/"
cp LICENSE "$out/licenses/st.txt"
cp "$work/xft/COPYING" "$out/licenses/libXft.txt"
cp /usr/share/doc/libxrender-dev/copyright "$out/licenses/libXrender.txt"
cat /usr/share/doc/libfribidi-dev/copyright /usr/share/common-licenses/LGPL-2.1 > "$out/licenses/FriBidi.txt"
cp "$work/kawkab/OFL.txt" "$out/licenses/KawkabMono.txt"
chmod -R u=rwX,go=rX "$out"
cd "$work"
tar --sort=name --mtime=@$SOURCE_DATE_EPOCH --owner=0 --group=0 --numeric-owner -cf - st-arabic | gzip -9n > "/out/st-arabic-$version-x86_64.tar.gz"
