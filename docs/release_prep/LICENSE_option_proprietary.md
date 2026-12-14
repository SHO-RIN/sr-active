> **採用（2026-12-13、オーナーが決定）。** 本番は、ルートの LICENSE.md（この文書の点線より下と同じ内容）です。以下の突き合わせ表は記録として残しています。

# DRAFT – 要確認（法的助言ではない） / DRAFT – to be reviewed (not legal advice)

> **これは案 (b) の下書きです。JUCE の商用ライセンス（Starter など）で使い、バイナリは無料で配布し、ソースは All rights reserved にする場合の案です。**
> 採用する場合は、この文書の点線より下だけを LICENSE.md にします。今の LICENSE.md と内容はほぼ同じで、違いは次の 3 点です。
> - 無保証
> - 商標
> - JUCE の扱い
>
> **JUCE 9 EULA との突き合わせ**
> - 出典: JUCE 9 End User Licence Agreement（https://juce.com/legal/juce-9-licence/）。版番号の表記はありません。変更履歴によると、2026-06-17 に公開され、2026-12-10 に改訂されています（1.2.1、1.13、AGPLv3 の前文など）。
> - 本文を読んだのは Windows 側のセッションです（2026-12-13）。この文書を書いたセッションからは juce.com に接続できず、原文を直接は確認していません。採用する前に、オーナーか専門家が原文で確認してください。条文番号は 2026-12-10 の改訂版のものです。
>
> | # | 確認項目 | EULA の該当箇所と内容 | 結論 |
> |---|---|---|---|
> | 1 | Starter の条件と、SR-ZONE の売上の扱い | 1.2 / 1.2.1: Starter は無料で、売上または資金調達が 2 万ドルまで。毎日判定し、直近 12 か月の合計で見る。事業者とその関連会社の全収入を合算する | **SR-ZONE の売上も含まれる。** 合計が 2 万ドルを超えたら、上位の区分を買うか、開発と配布をやめる（1.14） |
> | 2 | 全製品で同じライセンスにする条件 | 1.13: "at any one time, all of your Products and all of your use of the Framework are under a single Licence Type"（対象は Starter / Indie / Pro）。前文: "The AGPLv3 is a separate alternative to this Agreement" | 案 (b) は SR-ZONE と SR-ACTIVE がどちらも Starter なので、矛盾しない。**残る確認事項:** SR-ZONE は JUCE 8 の EULA、SR-ACTIVE は JUCE 9 の EULA で使うことになる。この扱いが 1.13 に合うかを確認する。→ JUCE から非公式の回答あり（2026-12-13、info@juce.com。法的助言ではなく、JUCE〔Raw Material Software〕を拘束しないと明記）: 対応不要（"the EULAs are almost identical"）。AGPLv3 と商用ライセンスの併用は明記がないが、同じ回答で "This will not be a problem in practice" |
> | 3 | 製品の EULA に必須の条項 | 必須の条項は見つからなかった。関係する条文: 2.3（Framework がオープンソースのライセンスの対象になる行為の禁止。例: ソースの開示、派生物へのライセンス、無料での再配布）、2.4（法律で認められる場合を除き、Framework のリバースエンジニアリングを禁止）、2.9（JUCE の著作権表示を消さない）、8.5.3（契約が終わっても、配布済みの製品はユーザーが使い続けられる） | EULA_option_proprietary.txt の第 5 条（リバースエンジニアリングの禁止、表示を消さない）と第 9 条（JUCE の権利は与えない）は、2.3 / 2.4 / 2.9 と同じ方向。第 10 条（違反時の終了）は利用者側の終了の話で、8.5.3 とは関係しない |
> | 4 | スプラッシュ画面や「Made with JUCE」の表示義務 | JUCE 8 と 9 の EULA、価格ページのどれにも見当たらない。10.2: JUCE は SR-AUDIO の名前とロゴを宣伝に使える。info@juce.com に連絡すれば断れる | 表示義務はない。10.2 を断るかどうかはオーナーが決める |
> | 5 | ソースを公開したまま商用ライセンスで使ってよいか | はっきり書いた条文はない。関係する条文: 1.4（製品の権利は自分のもの）、1.17（Framework やその一部を単体で配布しない）、2.3（前述） | JUCE をリポジトリに入れず、ビルド時に取得している今の形なら、矛盾は見当たらない。**ただし明記されていないので、確認事項として残す** |
> | 6 | 届け出 | 受諾（ダウンロードや使用）だけで成立する。届け出の義務はない。記録を残す義務がある（1.8、2.5、10.3） | 売上・資金調達の記録を残す。Starter のダウンロードにアカウントが必要かは未確認 |

---

# License / ライセンス

Copyright (c) 2026 SR-AUDIO. All rights reserved.

## The SR-ACTIVE plug-in (binaries)

The SR-ACTIVE plug-in is distributed free of charge. Its use is governed by the SR-ACTIVE End User License Agreement shown by the installer (also in EULA.txt). You may use it for any purpose, including commercial music and audio production.

## This source code

This source code is published for reference only. No permission is granted to copy, modify, redistribute or sell this source code or any part of it, or builds made from it, without prior written permission from SR-AUDIO. Publishing the source does not grant a licence under any patent, copyright or trademark of SR-AUDIO.

## No warranty

THE SOFTWARE AND THIS SOURCE CODE ARE PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT. TO THE EXTENT PERMITTED BY LAW, SR-AUDIO IS NOT LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY ARISING FROM THEIR USE.

## Trademarks

"SR-AUDIO", "SR-ACTIVE" and the SR-AUDIO logos are trademarks of SR-AUDIO. No permission is granted to use them.

## Third-party components

- SR-ACTIVE is built with the JUCE framework, used by SR-AUDIO under a commercial JUCE licence. This repository does not contain JUCE. The JUCE framework is not licensed to you by this file. To build or use JUCE yourself, you need your own JUCE licence (see https://juce.com/legal/).
- Other third-party components (the VST3 SDK, fonts, etc.) are under their own licences. See THIRD_PARTY_NOTICES.md and the `licenses/` folder.

---

## SR-ACTIVE プラグイン（バイナリ）

SR-ACTIVE のプラグインは無料で配布しています。使用には、インストーラーが表示する SR-ACTIVE 使用許諾契約（EULA.txt）が適用されます。商用の楽曲や音声の制作を含め、どのような目的にも使えます。

## このソースコード

このソースコードは参考のために公開しているものです。次のことは、SR-AUDIO の書面による許可なく行えません（無断転用禁止）。
- このソースコード（一部を含む）や、それから作ったビルドを複製・改変・再配布・販売すること

ソースを公開していても、SR-AUDIO の特許・著作権・商標の使用を許諾するものではありません。

## 無保証

本ソフトウェアとこのソースコードは「現状のまま」提供し、明示・黙示を問わず、どのような保証もしません（商品性、特定の目的への適合性、権利の非侵害を含む）。法律で認められる範囲で、SR-AUDIO はこれらの使用から生じた請求、損害、その他の責任を負いません。

## 商標

「SR-AUDIO」「SR-ACTIVE」の名前と SR-AUDIO のロゴは、SR-AUDIO の商標です。使用は許諾していません。

## サードパーティのコンポーネント

- SR-ACTIVE は JUCE フレームワークで作っています。JUCE は、SR-AUDIO が商用の JUCE ライセンスの条件で使っています。
- このリポジトリに JUCE は含まれておらず、このファイルは JUCE の使用をあなたに許諾するものではありません。JUCE を自分でビルド・使用するには、あなた自身の JUCE ライセンスが必要です（https://juce.com/legal/ を参照）。
- ほかのサードパーティのコンポーネント（VST3 SDK、フォントなど）は、それぞれのライセンスに従います。THIRD_PARTY_NOTICES.md と `licenses/` フォルダーを参照してください。
