# SR-ACTIVE v1.0.0 — リリースノート / Release notes（下書き / DRAFT）

[English below](#english)

**SR-ACTIVE — SR-AUDIO 独自の Vintage Bass Preamp**（無料）

SR-AUDIO の最初の無料プラグインです。ベースの DI 録音にかけるプリアンプで、ノブを回すだけで、太い低音とはっきりした高音を作れます。

## 機能
- **INPUT / OUTPUT**（各 -24〜+24 dB）: 入力と出力のレベル調整。プリセットを切り替えても変わりません。
- **GAIN**（-12〜+12 dB）: プリアンプに入る音量。上げるほど濃く歪みます。上げた分の約半分だけ音量が上がるように、自動で補正します。
- **BASS**（50 Hz で ±19.2 dB）/ **TREBLE**（6 kHz で ±20.8 dB）: 低音と高音。12 時がニュートラルです。
- **VOLUME**（-∞〜+12 dB）: プリアンプの出力。
- 挿しただけで分かる味付け: ノブ 12 時で、低音と高音が少し持ち上がり、500 Hz 付近が引っ込み、倍音で太くなります。
- **BYPASS**: 原音をそのまま出力します。切り替えのノイズはありません。
- **IN / OUT ランプ**: 入力と出力のレベルを、緑・黄・赤で表示します。黄は強く弾いたときのしっかりしたレベル（-12 dBFS 以上）、赤はピークが上限に近いこと（-3 dBFS 以上）を示します。
- **プリセット**: ファクトリープリセット 5 個（Default と Cut シリーズ 4 個）と、ユーザープリセットの保存。
- **レイテンシー 0**（遅延なし）。
- 44.1〜192 kHz、モノラル / ステレオ。
- 無料、機能の制限なし、アカウント登録・ライセンスキー・インターネット接続は不要、通信なし。商用の楽曲制作に使えます。

## 動作環境
| | Windows | macOS |
|---|---|---|
| OS | Windows 10 / 11（64 ビット、x64） | macOS 10.13 以降（ビルド設定上の最小。古い macOS の実機では未確認） |
| CPU | x64 | Apple Silicon / Intel（Universal） |
| 形式 | VST3 | VST3 / AU |
| ホスト | VST3 に対応した DAW | VST3 または AU に対応した DAW |

確認した環境: Windows 11 Home（64 ビット）+ PreSonus Studio One 7.2.3（VST3）。macOS 27.2.1（Apple Silicon）+ Fender Studio Pro 8.1.2（AU / VST3）。Logic Pro と GarageBand、Intel Mac の実機では未検証です。ほかの OS と DAW も未検証です。

## 既知の制限
- **Windows: SmartScreen の警告が出ます。** インストーラーにコード署名をしていないためです。「詳細情報」→「実行」で進めます（手順はダウンロードページを参照）。
- macOS は、署名・公証済みの pkg だけを配布します。
- AAX（Pro Tools）、CLAP、LV2、Linux、Windows ARM64 のネイティブ版には対応していません。
- 特定のハードウェアを再現した製品ではありません。SR-AUDIO が独自に設計した DSP です。

## ファイル
| ファイル | SHA-256 |
|---|---|
| SR-ACTIVE_1.0.0_Windows_Setup.exe | [記入] |
| SR-ACTIVE-v1.0.0-Windows-VST3.zip | [記入] |
| SR-ACTIVE_1.0.0_macOS.pkg | [記入] |

---

本製品はSR-AUDIOが独自に開発したソフトウェアです。Bartolini, Inc.との提携、承認、協賛関係はありません。第三者の商標はそれぞれの権利者に帰属します。

VST は Steinberg Media Technologies GmbH の商標です。Audio Units は Apple Inc. の商標です。

---

<a id="english"></a>
# SR-ACTIVE v1.0.0 — Release notes (DRAFT)

**SR-ACTIVE — SR-AUDIO's own Vintage Bass Preamp** (free)

SR-AUDIO's first free plug-in. A preamp for bass DI recordings: turn a few knobs for a full low end and a clear top end.

## Features
- **INPUT / OUTPUT** (-24 … +24 dB each): input and output trims. Switching presets does not change them.
- **GAIN** (-12 … +12 dB): level into the preamp. Higher settings add more drive. The output level is compensated automatically, so it rises by only about half the GAIN change.
- **BASS** (±19.2 dB at 50 Hz) / **TREBLE** (±20.8 dB at 6 kHz). Values are changes from the built-in voicing.
- **VOLUME** (-inf … +12 dB): preamp output.
- A voicing you hear as soon as you insert it: at 12 o'clock the lows and highs are lifted, the area around 500 Hz is cut, and harmonics add thickness.
- **BYPASS**: passes the original signal through unchanged, with no clicks when switching.
- **IN / OUT LEDs**: input and output level in green, yellow and red. Yellow marks a solid playing level (-12 dBFS and up), red marks peaks close to full scale (-3 dBFS and up).
- **Presets**: 5 factory presets (Default and the four Cut presets), plus user presets you can save.
- **Zero latency.**
- 44.1–192 kHz, mono / stereo.
- Free, with no feature limits. No account, licence key or internet connection is needed, and the plug-in makes no network connections. Commercial music production is fine.

## System requirements
| | Windows | macOS |
|---|---|---|
| OS | Windows 10 / 11 (64-bit, x64) | macOS 10.13 or later (the build's minimum; not checked on older macOS hardware) |
| CPU | x64 | Apple Silicon / Intel (Universal) |
| Format | VST3 | VST3 / AU |
| Host | A DAW that supports VST3 | A DAW that supports VST3 or AU |

Tested: Windows 11 Home (64-bit) + PreSonus Studio One 7.2.3 (VST3). macOS 27.2.1 (Apple Silicon) + Fender Studio Pro 8.1.2 (AU / VST3). Not tested in Logic Pro or GarageBand, or on an Intel Mac. Other OS versions and DAWs are untested.

## Known limitations
- **Windows: SmartScreen shows a warning**, because the installer is not code-signed. Click "More info", then "Run anyway" (see the download page for the steps).
- On macOS, only the signed and notarized pkg is distributed.
- No AAX (Pro Tools), CLAP, LV2, Linux or native Windows ARM64 version.
- This product does not reproduce any particular hardware. The DSP is SR-AUDIO's own design.

## Files
| File | SHA-256 |
|---|---|
| SR-ACTIVE_1.0.0_Windows_Setup.exe | [fill in] |
| SR-ACTIVE-v1.0.0-Windows-VST3.zip | [fill in] |
| SR-ACTIVE_1.0.0_macOS.pkg | [fill in] |

---

This product is independently developed by SR-AUDIO and is not affiliated with, endorsed by, or sponsored by Bartolini, Inc. All third-party trademarks belong to their respective owners.

VST is a trademark of Steinberg Media Technologies GmbH. Audio Units is a trademark of Apple Inc.
