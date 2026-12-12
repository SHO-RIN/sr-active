# SR-ACTIVE — Vintage Bass Preamp (SR-AUDIO 第0弾・無料)

JUCE 9.0.5（SR-ZONEと同じ固定版）/ C++17。Windows VST3、macOS VST3・AU（Universal）、モノラル/ステレオ、0レイテンシー。

## 状態
音色確定（開発手順 1〜8 完了）。次は DAW 検証・インストーラー・配布物。
Prototype A（基本EQ）と Prototype B（Interactive Tone Stack）は開発ビルドで切り替えられます。
製品版の音色は `Source/dsp/SRActiveDSP.h` の `Voicing` 既定値で固定: **Prototype A / 内部MID -9 dB / Q 2.0 ＋ Round 3「C1」（BASS 160 Hz・TREBLE 2.5 kHz シェルフ、中央から効くノブカーブ、ドライブ +6 dB）**（オーナー試聴で確定）。

## ドキュメント
- [DSP設計書](docs/DSP_Design_JA.md) — 方式、相互作用の式、公称値と実特性、レベル基準、サチュレーション、OS判断、MID候補
- [検証レポート](docs/Test_Report_JA.md) — 実施済み / 未検証の項目
- [マニュアル（日本語）](docs/Manual_JA.md) / [Manual (English)](docs/Manual_EN.md) — ドラフト
- 計測データ・グラフ: `docs/measurements/`、UIスナップショット: `docs/ui/`

## ビルド
```bash
# リリース（公開パラメーターは VOLUME / BASS / TREBLE / BYPASS のみ）
cmake -B build/release -DCMAKE_BUILD_TYPE=Release
cmake --build build/release --config Release

# 開発版（版数表示 "v1.0.0" をクリックすると DEV パネル: Prototype A/B、MID深さ/Q、サチュレーション、Round 3 候補 V1/C1/C2/C3）
cmake -B build/dev -DCMAKE_BUILD_TYPE=Release -DSR_ACTIVE_DEV=ON
```
JUCE 9.0.5 は自動取得されます（`-DSR_JUCE_PATH=...` で既存のJUCEを指定可）。

## 計測・試聴用ツール（JUCE不要）
```bash
g++ -O2 -std=c++17 -I Source tests/dsp_harness.cpp -o build/dsp_harness
./build/dsp_harness stress | bypass | bench
pip install numpy scipy matplotlib soundfile
python3 tools/measure_fr.py docs/measurements     # 周波数特性
python3 tools/measure_nl.py docs/measurements     # THD・倍音・エイリアシング
python3 tools/render_compare.py renders --input my_di.wav   # A/B・MID候補のラウドネス一致比較音源
```

## 構成
```
Source/dsp/SRActiveDSP.h   DSPコア（JUCE非依存。プラグインと計測ツールで同一コード）
Source/Parameters.*        パラメーター定義（ID固定）
Source/PresetManager.*     ファクトリー/ユーザープリセット（3パラメーターのみ）
Source/ui/SRLookAndFeel.*  SR-AUDIO共通化を想定したUIキット
Source/PluginProcessor.* / PluginEditor.*
installer/                 Windows(Inno Setup) / macOS(pkg + 署名 + 公証) スクリプト
.github/workflows/         Windows/macOS CI（pluginval・auval）— 未実行
```

## 識別子
- Manufacturer code `Srau`（SR-AUDIO 共通。SR-ZONE と同じ — Windows 連携セッションの情報で確定）
- Plugin code `SrAc`（製品版）/ `SrAd`（DEV 版）— SR-ZONE の `Srz1` と重複なし、AU 用に大文字を含む
- Bundle ID `com.sr-audio.sr-active` / `com.sr-audio.sr-active.dev`

## License

All rights reserved / 無断転用禁止. See [LICENSE.md](LICENSE.md).
