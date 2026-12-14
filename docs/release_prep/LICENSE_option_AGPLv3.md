> **不採用（参考）。** 2026-12-13、オーナーはライセンスを案 (b)（JUCE 9 の商用ライセンス Starter、バイナリ無料、ソースは All rights reserved）に決めました。この文書は検討の記録として残しています。

# DRAFT – 要確認（法的助言ではない） / DRAFT – to be reviewed (not legal advice)

> **これは案 (a)「AGPLv3 で全体を公開する場合」の下書きです。本番の LICENSE.md は置き換えていません。**
> 採用する場合の作業:
> 1. この文書の点線より下だけを LICENSE.md にする。
> 2. AGPLv3 の全文をリポジトリのルートに `COPYING` として置く。gnu.org の原文を、改変せずに置く。JUCE 9.0.5 の中にも同じ文書がある: `modules/juce_gui_extra/native/typescript/webview-interop/LICENSE-AGPL.md`。
> 3. 配布物（インストーラー、zip、pkg）に `COPYING` を入れる。ci/check_licenses.sh の必須ファイルにも加える。
> 4. ソースの各ファイルの先頭に、短い著作権表示を入れるかどうかを決める。
> 5. CONTRIBUTING.md（外部からのコードを受け入れる場合の CLA）、README の「ライセンス」節、THIRD_PARTY_NOTICES.md の JUCE の行を更新する。
>
> 確認してほしいこと:
> - AGPLv3 にすると、誰でもソースとビルドを複製・改変・再配布・販売できる。条件は、同じ AGPLv3 でソースを公開すること。「無断転用禁止」はできなくなる。守れるのは名前とロゴ（商標）だけ。
> - EULA で、AGPLv3 より厳しい制限（再配布の禁止、リバースエンジニアリングの禁止など）を加えることはできない（AGPLv3 第 10 条）。
> - 同梱しているサードパーティのライセンスは、どれも AGPLv3 と一緒に配布できる種類のもの（MIT、Apache-2.0、BSD、zlib、libpng、IJG、OFL）。ただし、組み合わせてよいかの最終判断は専門家に確認する。
> - JUCE 9 EULA 1.13 は、Starter / Indie / Pro の中で、全製品を同じ区分にすることを求めている。前文には "The AGPLv3 is a separate alternative to this Agreement" とある。SR-ZONE を商用ライセンスのままにして、SR-ACTIVE だけを AGPLv3 にしてよいかは明記されておらず、JUCE に問い合わせ中（Windows 側が 2026-12-13 に確認。詳しくは LICENSE_option_proprietary.md の突き合わせ表）。回答が出るまで、この案は採用しない。→ JUCE から非公式の回答あり（2026-12-13、info@juce.com。法的助言ではなく、JUCE〔Raw Material Software〕を拘束しないと明記）: 併用は "This will not be a problem in practice"。AGPLv3 で公開した自分のコードを非公開の製品で再利用することも "Yes"。将来 AGPLv3 を選び直す場合も、JUCE の非公式見解では実務上問題ない。
> - 今のコードは、すべて SR-AUDIO が書いたもの（外部からのプルリクエストは受け付けていない）。そのため、SR-AUDIO がライセンスを選べる。

---

# License / ライセンス

SR-ACTIVE
Copyright (C) 2026 SR-AUDIO

This program is free software: you can redistribute it and/or modify it under the terms of the GNU Affero General Public License as published by the Free Software Foundation, version 3 of the License.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for more details.

You should have received a copy of the GNU Affero General Public License along with this program (the file `COPYING`). If not, see <https://www.gnu.org/licenses/>.

## Source code

The complete source code for each released version of SR-ACTIVE is available at:
<https://github.com/SHO-RIN/sr-active> (the tag for each version, for example `v1.0.0`)

## Trademarks

The names "SR-AUDIO" and "SR-ACTIVE" and the SR-AUDIO logos are trademarks of SR-AUDIO. The GNU Affero General Public License does not grant permission to use them (GNU AGPLv3, section 7(e)). If you distribute a modified version, please give it a different name, and do not suggest that SR-AUDIO made or endorses it. You may still state truthfully that your version is based on SR-ACTIVE.

## Third-party components

SR-ACTIVE uses the JUCE framework under the GNU AGPLv3, and other third-party components under their own licences. See THIRD_PARTY_NOTICES.md and the `licenses/` folder.

---

本プログラムはフリーソフトウェアです。Free Software Foundation が公表した GNU Affero General Public License 第 3 版の条件に従って、再配布や改変ができます。

本プログラムは役に立つことを願って配布していますが、**無保証**です。商品性や特定の目的への適合性についての黙示の保証もありません。詳しくは GNU Affero General Public License を参照してください。

本プログラムには GNU Affero General Public License の写し（`COPYING`）が付いています。付いていない場合は <https://www.gnu.org/licenses/> を参照してください。正式な条件は英語の原文です。この日本語は参考訳です。

## ソースコード

SR-ACTIVE の各バージョンの完全なソースコードは、<https://github.com/SHO-RIN/sr-active> で入手できます（各バージョンのタグ。例: `v1.0.0`）。

## 商標

「SR-AUDIO」「SR-ACTIVE」の名前と SR-AUDIO のロゴは、SR-AUDIO の商標です。GNU AGPLv3 は、これらを使う許可を含みません（GNU AGPLv3 第 7 条 (e)）。改変版を配布する場合は、別の名前を付けてください。また、SR-AUDIO が作った、または推奨していると受け取られる表示はしないでください。「SR-ACTIVE をもとにしている」と事実どおり書くことはできます。

## サードパーティのコンポーネント

SR-ACTIVE は、JUCE フレームワークを GNU AGPLv3 の条件で使っています。ほかのサードパーティのコンポーネントは、それぞれのライセンスに従います。THIRD_PARTY_NOTICES.md と `licenses/` フォルダーを参照してください。
