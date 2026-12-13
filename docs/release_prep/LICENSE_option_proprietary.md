# DRAFT – 要確認（法的助言ではない） / DRAFT – to be reviewed (not legal advice)

> **これは案 (b) の下書きです。JUCE の商用ライセンス（Starter など）で使い、バイナリは無料で配布し、ソースは All rights reserved にする場合の案です。本番の LICENSE.md は置き換えていません。**
> 採用する場合は、この文書の点線より下だけを LICENSE.md にします。今の LICENSE.md と内容はほぼ同じで、違いは次の 3 点です。
> - 無保証
> - 商標
> - JUCE の扱い
>
> **JUCE EULA との突き合わせ（未完了）**
> - この下書きは、JUCE EULA の本文と照らし合わせていません。このセッションからは juce.com に接続できず、Windows 側の連絡にあった「JUCE EULA 1.11」の本文を読めていないためです。
> - JUCE 9.0.5 の LICENSE.md で確認できたのは、次の 2 点だけです:
>   - JUCE のモジュールは、AGPLv3 と、商用の JUCE licence（https://juce.com/legal/juce-9-licence/）のデュアルライセンスである。
>   - JUCE チームは、ライセンスに合っているかの確認や、法的助言はしない。
> - 採用する前に、JUCE EULA の本文で次の項目を確認してください。
>   1. 選んだ区分（Starter など）の条件。売上・資金調達の上限があるか、SR-AUDIO の他製品（SR-ZONE）の売上も合算されるか。
>   2. 「すべての製品で同じ種類のライセンスを使う」条件の有無と範囲（THIRD_PARTY_NOTICES.md に、以前の確認として記録がある）。SR-ZONE が使っているライセンスと合っているか。
>   3. 製品の EULA に入れなければならない条項があるか。たとえば次のようなもの。
>      - JUCE の部分について、利用者に権利を与えないこと
>      - JUCE の作者に対する保証・責任の否認
>      - リバースエンジニアリングの扱い
>   4. スプラッシュ画面や「Made with JUCE」などの表示義務があるか。
>   5. ソースを公開したまま（「参考のため」）商用ライセンスで使ってよいか。JUCE の部分は、このリポジトリに含めていない（ビルド時に取得する）。
>   6. 登録や届け出が必要か。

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
