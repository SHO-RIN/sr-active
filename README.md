# SR-ACTIVE — Vintage Bass Preamp (SR-AUDIO 第0弾・無料)

[English below](#sr-active--vintage-bass-preamp-english)

![SR-ACTIVE](docs/ui/snapshot_slap_1x.png)

SR-AUDIO 独自の Vintage Bass Preamp（無料のオーディオプラグイン）。Free audio plug-in for bass: SR-AUDIO's own Vintage Bass Preamp for Windows (VST3) and macOS (VST3 / AU).

JUCE 9.0.5（固定版）/ C++17。Windows VST3、macOS VST3・AU（Universal）、モノラル/ステレオ、0レイテンシー。

## 状態
音色確定（開発手順 1〜8 完了）。次は DAW 検証・インストーラー・配布物。バージョンは `VERSION` ファイル（現在 1.0.0）。
Prototype A（基本EQ）と Prototype B（Interactive Tone Stack）は開発ビルドで切り替えられます。
製品版の音色は `Source/dsp/SRActiveDSP.h` の `Voicing` 既定値で固定: **Prototype A ＋ 候補「S3」（内部MID -11 dB / Q 1.45、BASS 250 Hz・TREBLE 1.6 kHz シェルフ、12時で +4 / +3.25 dB、最大 ±19.2 dB @50 Hz / ±20.8 dB @6 kHz、中央から効くノブカーブ、ドライブ +17 dB）**（試聴で決定。試聴用ビルドは `-DSR_ACTIVE_VOICING=…`）。

## ドキュメント
- [DSP設計書](docs/DSP_Design_JA.md) — 方式、相互作用の式、公称値と実特性、レベル基準、サチュレーション、OS判断、MID候補
- [検証レポート](docs/Test_Report_JA.md) — 実施済み / 未検証の項目
- [マニュアル（日本語）](docs/Manual_JA.md) / [Manual (English)](docs/Manual_EN.md)
- 計測データ・グラフ: `docs/measurements/`、UIスナップショット: `docs/ui/`

## ビルド
```bash
# リリース（公開パラメーターは GAIN / VOLUME / BASS / TREBLE / BYPASS のみ）
cmake -B build/release -DCMAKE_BUILD_TYPE=Release
cmake --build build/release --config Release

# 開発版（版数表示 "v1.0.0" をクリックすると DEV パネル: Prototype A/B、MID深さ/Q、サチュレーション、Round 3 候補 V1/C1/C2/C3）
cmake -B build/dev -DCMAKE_BUILD_TYPE=Release -DSR_ACTIVE_DEV=ON
```
JUCE 9.0.5 は自動取得されます（`-DSR_JUCE_PATH=...` で既存のJUCEを指定可）。

## 計測・試聴用ツール（JUCE不要）
```bash
g++ -O2 -std=c++17 -I Source tests/dsp_harness.cpp -o build/dsp_harness
./build/dsp_harness stress | bypass | blocksize | latency | cpu | bench
pip install numpy scipy matplotlib soundfile
python3 tools/measure_fr.py docs/measurements     # 周波数特性
python3 tools/measure_nl.py docs/measurements     # THD・倍音・エイリアシング
python3 tools/render_compare.py renders --knobs 25,50,75 --input my_di.wav   # 候補 × ノブ位置の比較音源
python3 tools/preset_loudness.py                  # プリセットの VOLUME（ラウドネス補正）
```

## 構成
```
Source/dsp/SRActiveDSP.h   DSPコア（JUCE非依存。プラグインと計測ツールで同一コード）
Source/Parameters.*        パラメーター定義（ID固定）
Source/PresetManager.*     ファクトリー/ユーザープリセット（GAIN・VOLUME・BASS・TREBLE）
Source/ui/SRLookAndFeel.*  SR-AUDIO共通化を想定したUIキット
Source/PluginProcessor.* / PluginEditor.*
installer/                 Windows(Inno Setup) / macOS(pkg + 署名 + 公証) スクリプト
ci/leak_guard.sh           公開リポジトリ用の流出チェック（ファイル名だけを表示）
.github/workflows/         build.yml（push ごと: 流出チェック → Windows/macOS ビルド・テスト・pluginval・auval）
                           release.yml（v タグ: 流出チェック → ビルド・テスト → Releases に「下書き」。公開はオーナー）
```

## 識別子
- Manufacturer code `Srau`（SR-AUDIO 共通。SR-ZONE と同じ — Windows 連携セッションの情報で確定）
- Plugin code `SrAc`（製品版）/ `SrAd`（DEV 版）— SR-ZONE の `Srz1` と重複なし、AU 用に大文字を含む
- Bundle ID `com.sr-audio.sr-active` / `com.sr-audio.sr-active.dev`

## リリース手順（オーナーの承認後のみ）
1. `VERSION` を更新して main に push（CI 通過を確認）
2. `git tag vX.Y.Z && git push origin vX.Y.Z` → release.yml が Releases に**下書き**を作る（タグと VERSION が違うと失敗）
3. Mac 実機で署名・公証した pkg を下書きに追加し、UNSIGNED zip と差し替える
4. オーナーが内容を確認して「Publish」を押す

ビルドとテストだけを試すときは、Actions → release → Run workflow（下書きは作りません）。

## 不具合報告・コントリビューション
- 不具合は Issues の「不具合報告」フォームからお願いします（個人情報・ライセンスキーは書かないでください）。
- 外部からのプルリクエストは、現在は受け付けていません（[CONTRIBUTING.md](CONTRIBUTING.md)）。
- お問い合わせ / Contact: [CONTACT.md](CONTACT.md) · プライバシーポリシー / Privacy Policy: [PRIVACY.md](PRIVACY.md)

## 独自性・第三者の権利
SR-AUDIO 独自の DSP です。他社のソースコード、回路図、画像は使用していません。JUCE などのオープンソース部品は [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) のとおりです。参考にした公称値と非提携表記は、[マニュアル](docs/Manual_JA.md) と [DSP設計書 §0](docs/DSP_Design_JA.md) を参照してください。

## Windows で「PC が保護されました」と表示される場合
Windows 版のインストーラーにはコード署名をしていないため、初めて実行すると Windows SmartScreen の警告が出ることがあります。「**詳細情報**」→「アプリ: SR-ACTIVE_1.0.0_Windows_Setup.exe」と表示されたことを確認 →「**実行**」で進めてください。公式の配布ページからダウンロードしたファイルだけを実行してください。zip を使う場合は、展開する前に zip を右クリック →「プロパティ」→「**許可する**」にチェック →「OK」を押してください。

## ライセンス
- **プラグイン（バイナリ）:** 無料で配布しています。使用条件は [使用許諾契約（EULA）](docs/EULA.txt) のとおりです。商用の楽曲制作にも使えます。
- **ソースコード:** All rights reserved / 無断転用禁止。参考のために公開しています。複製・改変・再配布・販売には、SR-AUDIO の書面による許可が必要です。[LICENSE.md](LICENSE.md) を参照してください。
- **JUCE:** SR-AUDIO が JUCE 9 の商用ライセンス（Starter）で使っています。このリポジトリに JUCE は含まれず、ビルド時に取得します。JUCE を使ってビルドするには、あなた自身の JUCE ライセンスが必要です。ほかの部品は [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) を参照してください。

---

# SR-ACTIVE — Vintage Bass Preamp (English)

Free bass preamp plug-in by SR-AUDIO (first release). Free forever: no license key, no account, no internet connection, no telemetry; commercial use is fine.
Windows VST3, macOS VST3 / AU (Universal), mono / stereo, zero latency. JUCE 9.0.5 (pinned) / C++17.

- **Controls:** INPUT / OUTPUT trims (-24 … +24 dB), GAIN (-12 … +12 dB into the preamp), VOLUME (-inf … +12 dB), BASS (±19.2 dB at 50 Hz), TREBLE (±20.8 dB at 6 kHz), BYPASS, IN / OUT level LEDs, presets. A built-in voicing (lifted lows and highs, a cut around 500 Hz, harmonic thickness) is there as soon as you insert it.
- **Status:** sound finalised by the owner's listening tests. DAW testing, installers and distribution are in progress. Version: `VERSION` file.
- **Original DSP:** SR-AUDIO's own design. No other company's source code, schematics or images are used. Open-source components such as JUCE are listed in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md). Reference figures and the non-affiliation notice: [Manual](docs/Manual_EN.md) and [DSP design §0](docs/DSP_Design_JA.md).

## Documents
- [Manual (English)](docs/Manual_EN.md) / [マニュアル（日本語）](docs/Manual_JA.md)
- DSP design and test report (Japanese): [docs/DSP_Design_JA.md](docs/DSP_Design_JA.md), [docs/Test_Report_JA.md](docs/Test_Report_JA.md); measurements in `docs/measurements/`

## Build
```bash
cmake -B build/release -DCMAKE_BUILD_TYPE=Release           # release (GAIN / VOLUME / BASS / TREBLE / BYPASS only)
cmake --build build/release --config Release
cmake -B build/dev -DCMAKE_BUILD_TYPE=Release -DSR_ACTIVE_DEV=ON   # developer build (click "v1.0.0" for the DEV panel)
g++ -O2 -std=c++17 -I Source tests/dsp_harness.cpp -o build/dsp_harness   # DSP tests without JUCE
./build/dsp_harness latency | blocksize | stress | bypass | cpu
```
JUCE is fetched automatically (`-DSR_JUCE_PATH=...` to use a local copy).

## Bug reports / contributions
- Please use the "Bug report" issue form. Do not post personal information or license keys.
- External pull requests are not accepted at the moment (see [CONTRIBUTING.md](CONTRIBUTING.md)).

## If Windows says "Windows protected your PC"
The Windows installer is not code-signed, so Windows SmartScreen may warn you the first time you run it. Click "**More info**", check that it says "App: SR-ACTIVE_1.0.0_Windows_Setup.exe", then click "**Run anyway**". Only run files downloaded from the official download page. If you use the zip: before unzipping, right-click it → "Properties" → tick "**Unblock**" → "OK".

## License
- **Plug-in (binaries):** free of charge, under the [End User License Agreement](docs/EULA.txt). Commercial music production is fine.
- **Source code:** All rights reserved. Published for reference only. Copying, modifying, redistributing or selling it needs prior written permission from SR-AUDIO. See [LICENSE.md](LICENSE.md).
- **JUCE:** used by SR-AUDIO under the JUCE 9 commercial licence (Starter tier). JUCE is not included in this repository; it is fetched at build time. To build with JUCE you need your own JUCE licence. Other components: [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
