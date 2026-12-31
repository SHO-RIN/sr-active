# SR-ACTIVE 販売ページの文 / Store page copy（下書き / DRAFT）

配布ストアの商品ページにそのまま貼れるように書いています。見出しは `##`、箇条書きは `-` だけを使っています。ストアのエディターが Markdown に対応していない場合は、記号を外して貼ってください。
画像は SR-AUDIO 独自の UI スクリーンショット（`docs/ui/`）だけを使います。他社のロゴや製品写真は使いません。

---

## 日本語

### 商品名
SR-ACTIVE

### キャッチコピー（短い説明）
SR-AUDIO 独自の Vintage Bass Preamp。ノブを回すだけで、太い低音とはっきりした高音。無料です。

### 説明
SR-ACTIVE は、ベースの DI 録音のための無料プリアンプ・プラグインです。トラックの最初に挿して BASS と TREBLE を回すだけで、ヴィンテージ・アクティブらしい太い低音と、輪郭のはっきりした高音を作れます。GAIN を上げると、音が濃く、太く歪みます。SR-AUDIO が独自に設計した DSP です。

### 特徴
- **すぐに分かる 4 つのノブ**: GAIN、BASS、VOLUME、TREBLE。12 時がニュートラルで、少し回すだけで変化が分かります。
- **遅延ゼロ**: レイテンシーは 0 サンプル。録音中のモニターにも使えます。
- **ひと目で分かるランプ**: IN と OUT のランプで、入力と出力のレベルを確認できます。
- **プリセット 5 個**: Default と、バンドの中で音が抜ける Cut シリーズ（ふだん用・指弾き・ピック弾き・スラップ）。自分の設定も保存できます。
- **ずっと無料**: 機能の制限なし。アカウント登録・ライセンスキー・インターネット接続は不要で、通信もしません。商用の楽曲制作に使えます。

### 対応環境
- Windows 10 / 11（64 ビット）: VST3
- macOS 10.13 以降（Apple Silicon / Intel）: VST3、AU
- 44.1〜192 kHz、モノラル / ステレオ

### インストール方法
**Windows**
1. 「SR-ACTIVE_1.0.0_Windows_Setup.exe」をダウンロードして実行します。
2. 「Windows によって PC が保護されました」と表示されたら、「詳細情報」→「実行」を押します（インストーラーにコード署名をしていないため表示されます）。
3. 画面の案内に従ってインストールします。`C:\Program Files\Common Files\VST3\SR-AUDIO\` に入ります。
4. DAW でプラグインを再スキャンします。

インストーラーを使わない場合は、zip を展開して、`SR-ACTIVE.vst3` フォルダーを `C:\Program Files\Common Files\VST3\` にコピーしてください。

**macOS**
1. 「SR-ACTIVE_1.0.0_macOS.pkg」をダウンロードして開きます。
2. 画面の案内に従ってインストールします。VST3 と AU を選べます。
3. DAW でプラグインを再スキャンします。

### よくある質問
**本当に無料ですか？**
はい。機能の制限も期限もありません。ライセンスキーやアカウント登録も不要です。

**商用の楽曲に使えますか？**
はい。SR-ACTIVE を使って作った音は、あなたのものです。

**インターネットに接続しますか？**
いいえ。SR-ACTIVE は通信をしません。オフラインで使えます。

**Windows で「PC が保護されました」と出ます。**
インストーラーにコード署名をしていないため、Windows SmartScreen が表示しています。「詳細情報」→「実行」で進めてください。

**DAW に表示されません。**
DAW でプラグインを再スキャンしてください。Windows では `C:\Program Files\Common Files\VST3\` に、macOS では `/Library/Audio/Plug-Ins/VST3/`（AU は `/Library/Audio/Plug-Ins/Components/`）に入っているか確認してください。

**Pro Tools（AAX）や Linux に対応していますか？**
今は対応していません。

**特定のハードウェアを再現した製品ですか？**
いいえ。SR-AUDIO が独自に設計した DSP です。

**不具合を見つけました。**
[記入: 連絡先 / 不具合報告の URL]。メールアドレスなどの個人情報は、公開の場所に書かないでください。

---

本製品はSR-AUDIOが独自に開発したソフトウェアです。Bartolini, Inc.との提携、承認、協賛関係はありません。第三者の商標はそれぞれの権利者に帰属します。

VST は Steinberg Media Technologies GmbH の商標です。Audio Units は Apple Inc. の商標です。

---

## English

### Product name
SR-ACTIVE

### Tagline (short description)
SR-AUDIO's own Vintage Bass Preamp. A full low end and a clear top end, just by turning a few knobs. Free.

### Description
SR-ACTIVE is a free preamp plug-in for bass DI recordings. Put it first on the track and turn BASS and TREBLE: you get the full low end and defined top end of a vintage active bass. Turn up GAIN for a thicker, more driven sound. The DSP is SR-AUDIO's own design.

### Features
- **Four simple knobs**: GAIN, BASS, VOLUME and TREBLE. Centre is neutral, and a small turn makes an audible change.
- **Zero latency**: 0 samples, so you can use it while monitoring a recording.
- **Clear level LEDs**: IN and OUT LEDs show the input and output level.
- **5 presets**: Default plus the Cut set for standing out in a band mix (everyday, fingerstyle, pick, slap). Save your own settings too.
- **Free forever**: no feature limits. No account, licence key or internet connection is needed, and the plug-in makes no network connections. Commercial music production is fine.

### Compatibility
- Windows 10 / 11 (64-bit): VST3
- macOS 10.13 or later (Apple Silicon / Intel): VST3, AU
- 44.1–192 kHz, mono / stereo

### Installation
**Windows**
1. Download and run "SR-ACTIVE_1.0.0_Windows_Setup.exe".
2. If you see "Windows protected your PC", click "More info", then "Run anyway". (It appears because the installer is not code-signed.)
3. Follow the installer. The plug-in goes into `C:\Program Files\Common Files\VST3\SR-AUDIO\`.
4. Rescan plug-ins in your DAW.

Without the installer: unzip the zip and copy the `SR-ACTIVE.vst3` folder into `C:\Program Files\Common Files\VST3\`.

**macOS**
1. Download and open "SR-ACTIVE_1.0.0_macOS.pkg".
2. Follow the installer. You can choose VST3 and AU.
3. Rescan plug-ins in your DAW.

### FAQ
**Is it really free?**
Yes. No feature limits and no time limit. No licence key or account is needed.

**Can I use it on commercial music?**
Yes. The audio you make with SR-ACTIVE is yours.

**Does it connect to the internet?**
No. SR-ACTIVE makes no network connections and works offline.

**Windows says "Windows protected your PC".**
Windows SmartScreen shows this because the installer is not code-signed. Click "More info", then "Run anyway".

**It does not show up in my DAW.**
Rescan plug-ins in your DAW. Check that it is in `C:\Program Files\Common Files\VST3\` (Windows), or in `/Library/Audio/Plug-Ins/VST3/` and, for AU, `/Library/Audio/Plug-Ins/Components/` (macOS).

**Is there a Pro Tools (AAX) or Linux version?**
Not at the moment.

**Does it reproduce a particular piece of hardware?**
No. The DSP is SR-AUDIO's own design.

**I found a bug.**
[fill in: contact / bug report URL]. Please do not post personal information such as your e-mail address in public places.

---

This product is independently developed by SR-AUDIO and is not affiliated with, endorsed by, or sponsored by Bartolini, Inc. All third-party trademarks belong to their respective owners.

VST is a trademark of Steinberg Media Technologies GmbH. Audio Units is a trademark of Apple Inc.
