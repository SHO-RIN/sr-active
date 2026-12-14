# docs/release_prep — 配布準備の下書き / Release preparation drafts

**DRAFT.** ここにあるのは、SR-ACTIVE v1.0.0 を配布するための下書きです。ライセンスは 2026-12-13 に案 (b) に決まり、LICENSE.md と docs/EULA.txt に反映しました（下の「決定の記録」）。ほかの下書き（リリースノート、商品ページ、SmartScreen の案内）は、配布の時に本番へ反映します。ライセンス関係の文書は法的助言ではありません。

| ファイル | 内容 |
|---|---|
| RELEASE_CHECKLIST_JA.md | 公開までのチェックリスト（担当、オーナーの承認が必要な項目） |
| RELEASE_NOTES_v1.0.0.md | リリースノート（日英） |
| PRODUCT_PAGE_JA_EN.md | 配布ストアの商品ページの文（日英） |
| ANNOUNCEMENT_JA_EN.md | 告知文（SNS 用の短い版と長い版、日英） |
| SMARTSCREEN_GUIDE_JA_EN.md | Windows SmartScreen の案内（README・マニュアル用の文） |
| LICENSE_option_AGPLv3.md / EULA_option_AGPLv3.txt | ライセンス案 (a): AGPLv3 で公開する場合（**不採用・参考**） |
| LICENSE_option_proprietary.md / EULA_option_proprietary.txt | **採用。** ライセンス案 (b): JUCE の商用ライセンスで、バイナリ無料・ソースは All rights reserved の場合（JUCE 9 EULA との突き合わせ表あり。残る確認事項は表のとおり） |

## ライセンスの決定の記録（2026-12-13）

- オーナーが案 (b) に決定しました: JUCE 9 の商用ライセンス（Starter）で使い、バイナリは無料で配布し、ソースは All rights reserved（参考のために公開）とします。
- 本番のファイル:
  - LICENSE.md（LICENSE_option_proprietary.md の点線より下）
  - docs/EULA.txt（EULA_option_proprietary.txt から注記を外したもの）
  - THIRD_PARTY_NOTICES.md の JUCE の行
- **これらの文書は Claude が下書きしたもので、法的助言ではありません。弁護士などの専門家による確認は行っていません。**
- JUCE 9 EULA との突き合わせは、Windows 側のセッションが原文を読んで行いました（表は LICENSE_option_proprietary.md）。
- 未決定のまま外したもの: EULA の準拠法（第 12 条）。
- JUCE から非公式の回答あり（2026-12-13、info@juce.com。法的助言ではなく、JUCE〔Raw Material Software〕を拘束しないと明記）:
  - SR-ZONE（JUCE 8 の EULA）と SR-ACTIVE（JUCE 9 の EULA）が混ざること → 対応不要（"No, the EULAs are almost identical"）
  - AGPLv3（無料の製品）と Starter（有料の製品）の併用と 1.13 → "This will not be a problem in practice"（参考。SR-ACTIVE は Starter に統一済み）
  - AGPLv3 で公開した自分のコードを、非公開の製品で再利用してよいか → "Yes"（参考）
- まだ確認していないこと（JUCE への質問に含めていない）:
  - 自分のソースを公開したまま商用ライセンスで使うことが、EULA に明記されていないこと
  - Starter の入手にアカウントが必要か
- docs/EULA.txt は UTF-8（BOM 付き）です。Windows のインストーラー（Inno Setup）で日本語が文字化けしないように、BOM を付けています。インストーラーでの表示は、Windows と Mac の実機で確認する必要があります。
