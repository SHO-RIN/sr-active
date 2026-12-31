# SR-ACTIVE ユーザーマニュアル

**SR-ACTIVE — Vintage Bass Preamp** / SR-AUDIO / v1.0.0

ベース本体に載ったアクティブ・プリアンプを、DAW上で操作する感覚のプリアンプです。音作りの 3 つのノブ（GAIN・BASS・TREBLE）と VOLUME で、太い低音、煌びやかな高音、整理された中音域を作れます。

- 永久無料・機能制限なし・アカウント登録不要・ライセンスキー不要・インターネット接続不要
- 商用楽曲の制作に使用できます
- 対応: Windows VST3 / macOS VST3・AU（Apple Silicon・Intel）、モノラル・ステレオ、44.1〜192 kHz
- レイテンシー 0サンプル

## 動作環境
| | Windows | macOS |
|---|---|---|
| OS | Windows 10 / 11（64 ビット） | macOS（Apple Silicon / Intel） |
| 形式 | VST3 | VST3 / AU |
| ホスト | VST3 に対応した DAW | VST3 または AU に対応した DAW |

- macOS のビルド設定上の最小バージョンは 10.13 です。これは設定値で、10.13 の実機では確認していません。
- 確認済みの OS と DAW:
  - Windows 11 Home（64 ビット）+ PreSonus Studio One 7.2.3（VST3）
  - macOS 27.2.1（Apple Silicon）+ Fender Studio Pro 8.1.2（AU / VST3）
  - Logic Pro と GarageBand、Intel Mac の実機では未確認です（AU は、Apple の検証ツール auval でも確認しています）。
  - ほかの OS と DAW は未確認です。

## インストール
- **Windows**: インストーラーを実行すると、プラグインは `C:\Program Files\Common Files\VST3\SR-AUDIO\SR-ACTIVE.vst3` に入ります。マニュアルとライセンス文書は `C:\Program Files\SR-AUDIO\SR-ACTIVE\` に入ります。
  - 「Windows によって PC が保護されました」と表示された場合: インストーラーにコード署名をしていないためです。「詳細情報」→「実行」で進めてください。公式の配布ページからダウンロードしたファイルだけを実行してください。
- **macOS**: .pkg を実行すると、VST3 は `/Library/Audio/Plug-Ins/VST3/SR-ACTIVE.vst3`、AU は `/Library/Audio/Plug-Ins/Components/SR-ACTIVE.component` に入ります。マニュアルとライセンス文書は `/Library/Application Support/SR-AUDIO/SR-ACTIVE/` に入ります。
- DAWでプラグインを再スキャンしてください。

### 再スキャンしても表示されないとき
1. DAW の設定で、VST3（macOS の場合は AU も）が有効になっているか確認します。
2. 上の場所にファイルがあるか確認します（Windows: `SR-ACTIVE.vst3`、macOS: `SR-ACTIVE.vst3` と `SR-ACTIVE.component`）。
3. DAW を再起動して、もう一度再スキャンします。DAW によっては、プラグインの一覧を最初から作り直す機能があります。

## アンインストール
- **Windows**: 設定 →「アプリ」→「インストールされているアプリ」（Windows 10 は「アプリと機能」）で「SR-AUDIO SR-ACTIVE」を選び、「アンインストール」を押します。プラグイン、マニュアル、ライセンス文書が削除されます。
- **macOS**: 次のファイルとフォルダーを手で削除します（管理者のパスワードが必要です）。
  - `/Library/Audio/Plug-Ins/VST3/SR-ACTIVE.vst3`
  - `/Library/Audio/Plug-Ins/Components/SR-ACTIVE.component`
  - `/Library/Application Support/SR-AUDIO/SR-ACTIVE/`
- ユーザープリセットは、アンインストールしても残ります。不要なら、下の「プリセット」にある保存先のフォルダーを削除してください。

## 使い方
ベースのトラック（DI／ライン録音）の最初にインサートしてください。アンプシミュレーターやコンプレッサーの前段に置くと、ベース本体のプリアンプのように使えます。

### ノブ（中央の4つ、画面の左から順）
| ノブ | 範囲 | 内容 |
|---|---|---|
| **GAIN** | -12〜+12 dB | プリアンプに入る音量。上げるほど濃く・太く歪みます。音量は上げた分の約半分だけ大きくなるように自動で補正します（目安: +12 dB で約 +5〜6 dB。入力する音によって変わります）。0 dB では GAIN による増減がありません（プリアンプの音色は有効です） |
| **VOLUME** | -∞〜+12 dB | プリアンプの出力。12時が0 dB、左いっぱいで完全ミュート |
| **BASS** | ±19.2 dB（50 Hz） | 低音の太さ。80〜250 Hz付近を広く持ち上げる／削るので、少し回しただけで変化が分かります |
| **TREBLE** | ±20.8 dB（6 kHz） | 高音の輪郭。1.5 kHz付近から上に効き、スラップやピック弾きのアタックを前に出します |

- SR-ACTIVE は、挿しただけで分かる味付けにしています。ノブが12時のままでも、低音（50 Hz 付近 約 +4 dB）と高音（6 kHz 付近 約 +3 dB）が少し持ち上がり、500 Hz 付近が引っ込んで（約 -10 dB）、倍音で太くなります。BASS と TREBLE は、この音を基準に足し引きします。
- ノブの数値（0 dB など）は、この基準の音からの増減です。
### INPUT と OUTPUT（画面下の左右）
| ノブ | 範囲 | 内容 |
|---|---|---|
| **INPUT** | -24〜+24 dB | SR-ACTIVE に入る音量の調整。録音レベルが小さい・大きいときに、ここでそろえます。GAIN の前にかかるので、上げると歪みも増えます |
| **OUTPUT** | -24〜+24 dB | SR-ACTIVE から出る音量の調整。次のプラグインに送るレベルをここでそろえます |

- どちらも12時が0 dBです。
- INPUT と OUTPUT は全体の入出力の調整なので、プリセットを切り替えても変わりません（プリセットに保存されるのは GAIN・VOLUME・BASS・TREBLE です）。曲（DAWのプロジェクト）には保存されます。
- BYPASS 中は、INPUT と OUTPUT もかからず、原音がそのまま出ます。

- BASS と TREBLE のノブは、中央付近から効くカーブです（例: BASS を少し回した 60% 位置で約 +5.7 dB、75% 位置で約 +12.5 dB）。数値ボックスには実際に効いているdB値が表示されます。

### 操作
- **ダブルクリック**: 初期値に戻る
- **Ctrl（Mac: Cmd）+ドラッグ**: 微調整
- **数値ボックスをダブルクリック**: 数値を直接入力（例: `4.5`、`-3`。VOLUME をミュートにするときは `-inf`）
- **BYPASS**: 原音をそのまま出力（切り替え時のノイズなし）
- **IN ランプ**（INPUT の横）: INPUT をかけた後の入力レベル。緑＝音が入っている（-40 dBFS以上）、黄＝しっかりしたレベル（-12 dBFS以上）、赤＝ピークが上限に近い（-3 dBFS以上）。BYPASS中は INPUT をかける前の入力レベルを表示します
- **OUT ランプ**（OUTPUT の横）: 最終の出力レベル。緑・黄は IN と同じ基準。赤＝ピークが上限に近い（-3 dBFS以上）か、出力のソフトシーリングが働いている。赤が続くときは OUTPUT か VOLUME を下げてください
- **ソフトシーリング**: エフェクト音（wet）の上限は -0.1 dBFS です。-1.5 dBFS までは何もしません。それを超える分を、音割れの代わりになめらかに抑えます。BYPASS 中の原音にはかかりません。BYPASS の切り替え中（20 ms）は原音が混ざるので、原音のレベルが -0.1 dBFS を超えていると、その間だけ出力が -0.1 dBFS を超えることがあります

### 入力レベルとサチュレーション
通常の録音レベル（ピーク -12〜-6 dBFS）でも、ノブが中央のままで倍音が加わった、はっきり濃い音になります。入力が大きい状態でBASSを強くブーストすると、9 Vプリアンプが頑張っているような自然で非対称な飽和感がさらに増えます。クリーンにしたい場合は GAIN か INPUT を下げてください。より濃くしたい場合は GAIN を上げます。目安として、強く弾いたときに IN ランプが黄色に光り、ときどき赤が点く程度が、しっかり歪みが乗るレベルです。

### プリセット
Default / Studio Clean / Vintage Warm / Classic Slap / Modern Slap / Finger Style / Pick Attack / Deep Bass / Low Tuning / Mix Ready / Cut Default / Cut Finger / Cut Pick / Cut Slap
プリセットは GAIN・VOLUME・BASS・TREBLE の値を保存します（ファクトリープリセットは、Cut の 4 つが GAIN +2〜+3 dB、ほかは 0 dB）。「Cut」で始まる 4 つは、バンドの中で音が抜けるように、中高音域を持ち上げて GAIN を少し足したものです（ふだん用・指弾き・ピック弾き・スラップ）。名前の後ろの「*」は、今のノブの値がプリセットと違うことを示します（値を元に戻すと消えます）。
💾ボタンで現在の設定をユーザープリセットとして保存できます（保存先: Windows `%APPDATA%\SR-AUDIO\SR-ACTIVE\Presets`、macOS `~/Library/SR-AUDIO/SR-ACTIVE/Presets`）。

### ウィンドウサイズ
右下の角をドラッグして 75%〜200% に拡大縮小できます（高解像度ディスプレイ対応）。

## 問い合わせ・不具合報告
- 配布ページ: [記入: 配布ストアの商品ページの URL]
- 不具合報告: GitHub の Issues の「不具合報告」フォーム（https://github.com/SHO-RIN/sr-active/issues）。メールアドレスなどの個人情報は書かないでください。

## 注記
SR-ACTIVE は SR-AUDIO 独自の DSP です。他社のソースコード、回路図、画像は使用していません。JUCE などのオープンソース部品については、同梱の THIRD_PARTY_NOTICES.md と licenses フォルダーを参照してください。使用条件は、同梱の EULA.txt（使用許諾契約）のとおりです。

本製品はSR-AUDIOが独自に開発したソフトウェアです。Bartolini, Inc.との提携、承認、協賛関係はありません。第三者の商標はそれぞれの権利者に帰属します。
