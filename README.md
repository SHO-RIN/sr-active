# SR-ACTIVE — Vintage Bass Preamp (SR-AUDIO 第0弾・無料)

[English below](#sr-active--vintage-bass-preamp-english)

JUCE 9.0.5（固定版）/ C++17。Windows VST3、macOS VST3・AU（Universal）、モノラル/ステレオ、0レイテンシー。

## 状態
音色確定（開発手順 1〜8 完了）。次は DAW 検証・インストーラー・配布物。バージョンは `VERSION` ファイル（現在 1.0.0）。
Prototype A（基本EQ）と Prototype B（Interactive Tone Stack）は開発ビルドで切り替えられます。
製品版の音色は `Source/dsp/SRActiveDSP.h` の `Voicing` 既定値で固定: **Prototype A / 内部MID -9 dB / Q 2.0 ＋ 候補「C4」（BASS 250 Hz・TREBLE 1.6 kHz シェルフ、最大 ±19.2 dB @50 Hz / ±20.8 dB @6 kHz、中央から効くノブカーブ、ドライブ +12 dB）**（オーナー試聴で確定。試聴用ビルドは `-DSR_ACTIVE_VOICING=…`）。

## ドキュメント
- [DSP設計書](docs/DSP_Design_JA.md) — 方式、相互作用の式、公称値と実特性、レベル基準、サチュレーション、OS判断、MID候補
- [検証レポート](docs/Test_Report_JA.md) — 実施済み / 未検証の項目
- [マニュアル（日本語）](docs/Manual_JA.md) / [Manual (English)](docs/Manual_EN.md) — ドラフト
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
Source/PresetManager.*     プリセット（製品は Default のみ。GAIN / VOLUME / BASS / TREBLE）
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

## 独自性・第三者の権利
SR-AUDIO 独自の DSP です。他社のソースコード、回路図、画像は使用していません。JUCE などのオープンソース部品は [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) のとおりです。参考にした公称値と非提携表記は、[マニュアル](docs/Manual_JA.md) と [DSP設計書 §0](docs/DSP_Design_JA.md) を参照してください。

## ライセンス
- **プラグイン（バイナリ）:** 無料で配布しています。使用条件は [使用許諾契約（EULA）](docs/EULA.txt) のとおりです。商用の楽曲制作にも使えます。
- **ソースコード:** All rights reserved / 無断転用禁止。参考のために公開しています。複製・改変・再配布・販売には、SR-AUDIO の書面による許可が必要です。[LICENSE.md](LICENSE.md) を参照してください。
- **JUCE:** SR-AUDIO が JUCE 9 の商用ライセンス（Starter）で使っています。このリポジトリに JUCE は含まれず、ビルド時に取得します。JUCE を使ってビルドするには、あなた自身の JUCE ライセンスが必要です。ほかの部品は [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) を参照してください。

---

# SR-ACTIVE — Vintage Bass Preamp (English)

Free bass preamp plug-in by SR-AUDIO (first release). Free forever: no license key, no account, no internet connection, no telemetry; commercial use is fine.
Windows VST3, macOS VST3 / AU (Universal), mono / stereo, zero latency. JUCE 9.0.5 (pinned) / C++17.

- **Controls:** GAIN (-12 … +12 dB into the preamp), VOLUME (-inf … +12 dB), BASS (±19.2 dB at 50 Hz), TREBLE (±20.8 dB at 6 kHz), BYPASS, IN / OUT level LEDs, a Default preset. A fixed internal cut around 500 Hz gives the vintage-active character.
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

## License
- **Plug-in (binaries):** free of charge, under the [End User License Agreement](docs/EULA.txt). Commercial music production is fine.
- **Source code:** All rights reserved. Published for reference only. Copying, modifying, redistributing or selling it needs prior written permission from SR-AUDIO. See [LICENSE.md](LICENSE.md).
- **JUCE:** used by SR-AUDIO under the JUCE 9 commercial licence (Starter tier). JUCE is not included in this repository; it is fetched at build time. To build with JUCE you need your own JUCE licence. Other components: [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
