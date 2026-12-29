# Xperia mini pro SK17i | postmarketOS

Sony Ericsson Xperia mini pro **SK17i**（mango）のスライドキーボード、480×320の横画面、Wi-FiをpostmarketOSで使うためのコードです。記述はOpenAI GPT-6.3 Astraがほぼ書いてます。動作確認時はLinux 3.4.0-LX、ARMv7、postmarketOS v24.12、XorgとOpenboxを使用しました。

![alt text](image.png)

**このリポジトリ単体では起動しません。** ROM、microSDの内容、ファームウェア、ビルド済みバイナリは含みません。古いカーネルを使う実験向けの構成です。

## できること

| 機能 | 実装と確認範囲 |
|---|---|
| Wi-Fi | [wl12xx修正](patches/wl12xx-assoc.patch)で関連付け時のJOIN漏れを修正。実機でDHCP取得、外部ping、DNS対策後にHTTPSを確認 |
| 入力 | [XKB](overlay/usr/share/X11/xkb/symbols/sk17)でAlt＋Q～Pを数字、絵文字・記号キーを左Ctrlに割り当て。X上でCtrlの登録を確認 |
| タッチ | [panel.c](src/panel.c)でマルチタッチの先頭の接点から単一ポインターを生成。実機で横向きの指操作を確認 |
| キーボード照明 | [sk17-light.c](src/sk17-light.c)で開閉とキー入力に連動。30秒で消灯し、言語キーで自動照明を切り替える。サービス起動と閉状態を確認、点灯の目視確認は未実施 |
| 日本語 | [起動例](overlay/opt/sk17/jp)はFcitx 5、Anthy、xterm、Misc FixedとIPAゴシックを使用。11pxで起動したことを確認 |

## 試す

UbuntuにARMクロスコンパイラを用意して `make` を実行すると、照明とタッチの実行ファイルが build/ にできます。端末への書き込んでください。

- [ビルドとテスト](docs/build.md)
- [認証後に通信できなかった原因と確認方法](docs/wifi.md)
- [上流ソースとライセンス](NOTICE.md)

この構成は個人の実験記録です。SonyやpostmarketOSの公式配布物ではありません。公開前に新しいファイルの内容を点検し、必要なものだけを .gitignore の許可リストに追加してください。
