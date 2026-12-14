# SR-ACTIVE 検証レポート（第1回）

実施日: 2026-12-12 / 実施環境: Linux x86_64 クラウド開発環境（Windows・macOS・DAW・オーディオI/Fなし）
**実施していない項目は「未検証」と明記しています。**

## 1. 実施済み

| 項目 | 結果 | 記録 |
|---|---|---|
| ビルド（Linux VST3 / Standalone、release・dev） | 警告なし（LTO情報除く）で成功 | — |
| pluginval strictness 10（release・dev、Linux VST3） | **SUCCESS** | `measurements/pluginval_release_linux.log` |
| 周波数特性: BASS/TREBLE 9組み合わせ × Prototype A/B、振幅・位相 | §3参照 | `fr_table.txt`, `fr_proto*_9combos.png` |
| 50 Hz / 500 Hz / 6 kHz のゲイン確認 | 50 Hz・6 kHz は表示値±0.05 dB | `fr_table.txt` |
| 低域: Drop F 21.83 Hz / Low B 30.87 Hz / Low E 41.2 Hz | ニュートラル -0.19 / -0.09 / -0.06 dB。消失・異常歪みなし | `fr_table.txt`, `nl_table.txt` |
| MIDカット幅・位相、候補 -3/-6/-9 dB × Q1.5/2.0/3.0 | — | `fr_mid_candidates.png` |
| サンプルレート別特性（44.1〜192 kHz） | 最大偏差 A 0.29 dB / B 0.06 dB | `fr_samplerates.png` |
| THD / THD+N / H2〜H5 / DC（複数レベル・41 Hz・1 kHz） | -18 dBFSで THD -82 dB、DCは計測限界以下 | `nl_table.txt` |
| エイリアシング（ネイティブ vs 4x OS参照） | DSP設計書 §7.1 | `nl_table.txt` |
| 異常入力（NaN / Inf / ±1e30）、ランダムなバッファーサイズ 1〜4096、高速オートメーション、全6サンプルレート、無音テールのデノーマル | **PASS**（非有限値・デノーマル出力なし） | `stability_cpu.txt` |
| BYPASS | クロスフェード後に入力とビット完全一致、切替時の段差なし。完全バイパス中は NaN / Inf / +36 dBFS 超もそのまま通過（ビット一致）。44.1〜192 kHz | `round4_review_fixes.txt` |
| 出力ソフトシーリング | -1.5 dBFS 以下はビット一致、出力は -0.1 dBFS を超えない、単調、T で傾き 1.000000。CLIP 表示はシーリング前のレベル | `round4_review_fixes.txt` |
| 状態・プリセット | 状態の往復、壊れた状態のクランプ、ユーザープリセットの保存と再読み込み（フルレンジ）、範囲外ファイルのクランプ、fs 0 / NaN、単位表示: すべて PASS（`state_tests`） | `round4_review_fixes.txt` |
| CPU負荷（ステレオ48 kHz、1コア比） | 静的 0.33 %、常時オートメーション 1.2〜1.35 % | `stability_cpu.txt` |
| レイテンシー | 0サンプル（DAWへ0を報告） | — |
| UI描画（1x / 2x HiDPI、各状態） | モックアップ通りに描画 | `docs/ui/*.png` |
| 比較音源（A/B・MID候補、ラウドネス一致） | 合成信号で作成済み | `renders/`（ビルド成果物、Git管理外） |

## 2. 未検証（環境上実行できないもの）

| 項目 | 理由 / 対応 |
|---|---|
| Windows VST3 / macOS VST3・AUのビルドと動作 | Windows・Mac環境なし。`.github/workflows/build.yml`（pluginval・auval込み）を用意済み・**未実行** |
| DAW での確認 | **一部実施（2026-12-15 時点）。** Windows 11 Home + PreSonus Studio One 7.2.3（VST3）: オーナーが試聴。macOS 27.2.1（M2 Pro）+ Fender Studio Pro 8.1.2（44.1 kHz / 512 サンプル）: AU と VST3 の両方で、音が出る（IN / OUT の LED とメーターで確認。耳での確認はなし）、BYPASS、プリセットの切り替えと「*」、保存して開き直す、BASS のオートメーションの書き込みと読み込み、がすべて OK（Mac のセッションとオーナーが確認、7238740 のテスト用 pkg）。Cubase、REAPER、Logic Pro、GarageBand、Intel Mac は未検証 |
| AU検証（auval） | Macなし（CIに組み込み済み・未実行） |
| 保存・再起動後の復元（実DAW） | pluginvalの状態保存テストのみ通過。実DAWでは未確認 |
| 長時間動作（実DAW） | ハーネスで連続処理のみ。数時間の実DAW運用は未実施 |
| 複数インスタンス（実DAW） | pluginvalのみ |
| 実機との比較 | **実施していません**（実機なし） |
| 参考動画の試聴・解析 | **できませんでした**（到達不可） |
| 実際のベース演奏（指・ピック・スラップ、アクティブ/パッシブ、4/5/6弦）による聴感比較 | 実DI音源がないため合成音のみ。試聴はご本人による判断待ち |
| インストーラーの作成・署名・公証 | Windows: 537a4f3 の Setup.exe（署名なし）を、Windows 側のセッションがオーナーの PC で確認（2026-12-13、/VERYSILENT）。インストール先、アンインストーラーの場所（Program Files\SR-AUDIO\SR-ACTIVE）、アンインストールで全部消えること、ライセンス画面の日本語表示（オーナーが目視）: すべて OK。新しい環境（VM）では未検証。macOS: Mac 側のセッションで署名・公証を実施中（結果待ち） |

## 3. 既知の制限・注意
- 比較音源の素材は Karplus-Strong 方式の**合成ベース音**です。方向性の確認用で、最終判断には実DIをお使いください（`python3 tools/render_compare.py renders --input your_di.wav` で、お手持ちのDIから同条件の比較音源を作れます）。
- プリセットのVOLUME値は概算です。音色確定後に合わせ直します。
