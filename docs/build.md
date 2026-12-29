# ビルドとテスト

## ARM用の補助プログラム

Ubuntu 24.04 x86_64、GCC 13系を使用（WSL2）。リポジトリのルートで実行してください。

~~~sh
sudo apt-get install build-essential python3 patch git gcc-arm-linux-gnueabihf libc6-dev-armhf-cross
make
file build/mango-panel build/sk17-light
~~~

端末本体にインストールする場合は、入力デバイス名とシステム構成を先に確認してください。

- 照明は pm8xxx-keypad、gpio-slider、/sys/class/leds/keyboard-backlight を使用します。キーの内容を保存しません。OpenRCの例は overlay/etc/init.d/sk17-light で、実行ファイルの想定位置は /usr/local/sbin/sk17-light です。
- タッチは /dev/input/event3 が cyttsp-spi であることを確認し、/dev/uinput から仮想デバイスを作ります。X側で物理入力と仮想入力が重複しないようにしてください。Xorgの横画面設定は別途必要です。
- overlay/ は配置例です。XKBはシステムのxkeyboard-configを必要とします。日本語端末はmobileユーザー、D-Bus、Fcitx 5、Anthy、Openbox、xtermとフォントがある環境を前提とします。日本語変換エンジンの選択は別途行ってください。

## 無線ドライバの単体テスト

パッチ未適用のカーネルソースをリポジトリ外に用意します。以下はLinuxシェルの例です。

~~~sh
KERNEL_DIR=$(mktemp -d)
git -C "$KERNEL_DIR" init
git -C "$KERNEL_DIR" fetch --depth=1 https://github.com/LegacyXperia/android_kernel_semc_msm7x30.git 9c6f07f81e2c0bcb2bef75fa9716cc30f8942286
git -C "$KERNEL_DIR" checkout --detach FETCH_HEAD
make test KERNEL_DIR="$KERNEL_DIR"
~~~

テストは main.c を build/test に複製してから差分を適用し、認可関数の一部を抽出してホスト用にコンパイルします。未接続、通知失敗、再試行、重複通知、認可取り消し、再認可を模擬します。成功時の表示は `PASS 6 authorization checks` です。JOINのイベント順、実際の暗号化通信、ファームウェアの検証は実機試験が必要です。

カーネルに適用する場合は作業用コピーに対して `git -C "$KERNEL_DIR" apply --check "$PWD/patches/wl12xx-assoc.patch"` を実行し、適用できることを確認した上で同じコマンドから `--check` を外します。カーネル構成とモジュールのABIは一致させてください。

## 起動コードの参照

boot/init はBusyBox、musl、Bashパッケージ、専用のルート識別ファイルを前提とする実験環境用の初期処理です。boot/screen.c は Linux の font_8x16.c から生成した font.h が必要です。boot/pack.py は作業ディレクトリにある zImage と ramdisk.gz から本機固有のレイアウトで mango.img を生成します。tools/console-keys.py はカーネルツリーの drivers/tty/vt/defkeymap.c を書き換えるため、作業用コピーでのみ使用してください。これらは make の対象外です。
