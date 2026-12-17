# SR-ACTIVE v1.0.0 公開チェックリスト（下書き）

**DRAFT — 決定事項が出たら更新します。** この文書は作業の順番と担当を整理するためのもので、法的助言ではありません。

担当: **オーナー** / **Windows**（オーナーの PC の Claude セッション）/ **Mac**（Mac 実機での作業）/ **cloud**（このリポジトリを編集する Claude セッション）
印: 🔒 = オーナーの承認が必要 / 💴 = 費用が発生する可能性あり（契約前にオーナーの承認が必要）

配布ストア名は、公開リポジトリの漏洩チェックの対象語なので、この文書では「配布ストア」と書きます。

## A. 権利・ライセンス

| # | 項目 | 担当 | 印 | 状態 |
|---|---|---|---|---|
| A1 | JUCE のライセンス形態を決める | オーナー | 🔒 | **決定済み**（2026-12-13）: 案 (b)、JUCE 9 の商用ライセンス（Starter）。上限は SR-ZONE を含む全収入で、直近 12 か月 2 万ドル（JUCE 9 EULA 1.2.1）。JUCE から非公式の回答あり（2026-12-13、info@juce.com。法的助言ではなく、JUCE〔Raw Material Software〕を拘束しないと明記）: JUCE 8 と 9 の EULA の違いは対応不要（"the EULAs are almost identical"）。AGPLv3 と Starter の併用も実務上は問題なし（参考）。**未確認のまま:** ソース公開が明記されていないこと、Starter の入手にアカウントが要るか |
| A2 | LICENSE.md を差し替える | cloud | 🔒 | **済み**（案 (b)） |
| A3 | EULA を確定し、docs/EULA.txt にする（Windows インストーラーの `LicenseFile`、macOS pkg の `<license>`、check_licenses の必須ファイル） | オーナー → cloud | 🔒 | **済み**（EULA_DRAFT.txt は削除）。準拠法の条項は未決定。インストーラーでの日本語の表示: **Windows は確認済み**（2026-12-13、18b9506 の Setup.exe をオーナーが実際に動かして確認）。**Mac も確認済み**（0e465a0 の pkg、英語・日本語とも文字化けなし。Mac 側のセッションが目視）。その後、EULA.txt を 1 段落 1 行に整形（文面は同じ）。整形後の表示は、Mac の pkg（7238740）でオーナーが目視し、折り返しが自然であることを確認（2026-12-14、スクリーンショットなし）。Windows の Setup.exe での整形後の表示は未確認 |
| A4 | THIRD_PARTY_NOTICES.md の JUCE の行を書き換える | cloud | 🔒 | **済み** |
| A5 | README の「ライセンス」節を更新する（CONTRIBUTING.md は変更不要: 外部からのプルリクエストは受け付けない方針のまま） | cloud | 🔒 | **済み** |
| A6 | 公式 URL を決める。`CMakeLists.txt` の `COMPANY_WEBSITE`（今は `sr-audio.example`）を差し替える。プラグインのメタデータが変わるだけで、音は変わらない。差し替え後に CI と pluginval を再実行する | オーナー → cloud | 🔒 | 未着手 |
| A7 | 非提携表記が、マニュアル（日英）、販売ページ、リリースノートの最後に入っていることを確認する | cloud | | 下書きに記載済み |

## B. 品質確認

| # | 項目 | 担当 | 印 | 状態 |
|---|---|---|---|---|
| B1 | main の CI（leak-guard / Windows / macOS、pluginval strictness 10、auval、DSP テスト、state_tests）が全部 success | cloud | | 0688cda で success（2026-12-14） |
| B2 | DAW での確認（読み込み、音、BYPASS、プリセット、保存と再読み込み、オートメーション）。確認した DAW 名とバージョンを Test_Report に書く | Windows / Mac | | **完了。** Windows: Windows 11 Home（64 ビット、ビルド 26300）+ PreSonus Studio One 7.2.3（VST3）でオーナーが試聴。Mac（2026-12-15、Mac のセッションとオーナー）: macOS 27.2.1 / M2 Pro + Fender Studio Pro 8.1.2（44.1 kHz、512 サンプル）で、AU と VST3 の両方とも全項目 OK（7238740 のテスト用 pkg、コードは c2d6974 と同じ）。Logic Pro、GarageBand、Intel Mac は未検証 |
| B3 | 新しい環境（または VM）でインストールとアンインストールを確認する（Windows の Setup.exe、macOS の pkg） | Windows / Mac | | **Windows: 確認済み**（537a4f3、オーナーの PC。新しい環境ではない）。手順: 古い版の削除 → インストール → アンインストール → 再インストール。アンインストーラーは Program Files\SR-AUDIO\SR-ACTIVE にでき、アンインストールで VST3 と文書と空フォルダーまで消えることを確認。新しい環境（VM）と macOS の pkg は未検証。Windows Sandbox は、オーナーの PC が Windows 11 Home のため使えない可能性が高い |
| B4 | 通信をしないことを確認する（オフラインで動く、外部への接続がない） | Windows / Mac | | 未検証 |
| B5 | マニュアル（日英）の最終確認（v1.0.0、GAIN、IN / OUT ランプ、プリセット 10 個） | オーナー | 🔒 | 下書き |
| B6 | DEV ビルド（SR-ACTIVE DEV）が配布物に入っていないことを確認する | Windows / Mac | | release.yml は製品版だけをビルドする。オーナーの PC の c2d6974 の VST3 のバイナリには「SR-ACTIVE DEV」の文字列が 0 件（2026-12-14、Windows 側が確認）。Setup.exe の中身と pkg は、タグから作る公開用のビルドで確認する |

## C. ビルドと署名

| # | 項目 | 担当 | 印 | 状態 |
|---|---|---|---|---|
| C1 | `VERSION` が 1.0.0 であることを確認する | cloud | | 1.0.0 |
| C2 | Apple Developer Program の契約（Developer ID の証明書と公証に必要） | オーナー | | **契約済み**（2026-12-13 にオーナーが確認）。Mac に Developer ID Application / Developer ID Installer の証明書と、notarytool のプロファイルがあるかは C3 で確認する |
| C3 | Mac 実機で `NOTARY_POLL=1 installer/macos/build_pkg.sh 1.0.0` を実行し（`--wait` を使わず、`notarytool info` で 1 分ごとに確認する）、署名・公証・staple を行う。`spctl -a -vv -t install` と `stapler validate` で確認する。**公証には時間がかかることを見込んで、公開の 1 日以上前にタグから pkg を作り、公証に出す** | Mac | **テストで Accepted**（2026-12-14、7238740、コードは c2d6974 と同じ）: ビルド、テスト、pluginval（VST3 / AU）、auval、署名、公証（数分で Accepted、指摘なし）、staple、`stapler validate`、`spctl`（Notarized Developer ID）がすべて OK。オーナーの Mac でも codesign と auval が OK。この pkg はテスト用で、配布しない。その前に出した 2 件（95828a7、0e465a0）は、`--wait` が返らないまま、Apple 側で消えていた。公開用の pkg はタグから作り直して公証に出す |
| C4 | Windows のコード署名は v1.0.0 では行わない（証明書が有料のため）。SmartScreen の案内を販売ページと README に載せる（`SMARTSCREEN_GUIDE_JA_EN.md`）。署名するかどうかは今後オーナーが判断する | オーナー | 🔒💴 | 案内文の下書きあり |
| C5 | 配布ファイルの SHA-256 を記録し、リリースノートに載せる | cloud / Windows | | 未着手 |

## D. タグと GitHub の下書き

| # | 項目 | 担当 | 印 | 状態 |
|---|---|---|---|---|
| D1 | `v1.0.0` タグを作って push する（release.yml が GitHub Release の**下書き**を作る） | cloud | 🔒 | 承認待ち |
| D2 | 下書きから Windows の Setup.exe と zip を取り出す。macOS の UNSIGNED zip は配布に使わず、C3 の pkg を使う | Windows | | 未着手 |
| D3 | GitHub Release を公開するかどうかを決める（ライセンスが決まってから判断。公開しない場合は下書きのままにするか、削除する） | オーナー | 🔒 | 判断待ち |
| D4 | run の後に、Actions の artifact が 0 個になっていることを確認する（release.yml は windows / macos の 2 つを 1 日だけ作り、最後のジョブで削除する） | cloud / Windows | | 予行は OK（2026-12-16、release.yml の dry run〔workflow_dispatch、3e0b286〕: Windows のビルド・テスト・pluginval・ISCC・zip と、macOS のビルド・テスト・pluginval・auval・pkg がすべて success。artifact 0 個、Release 0 件）。本番はタグの run の後に確認する |

## E. 配布ストア

| # | 項目 | 担当 | 印 | 状態 |
|---|---|---|---|---|
| E0 | 配布ストアのアカウントの本人確認と、入金口座の審査 | オーナー | 🔒 | **再審査待ち**（2026-12-13 に提出 → 追加質問 3 件〔製品ページ・プライバシーポリシー・連絡先〕に 2026-12-17 に回答して再提出。回答先: README、PRIVACY.md、CONTACT.md）。E1〜E7 は未着手で、ストアにはファイルを 1 つも上げていない |
| E1 | 配布ストアで商品を作る（種別: Digital product。ライセンスキーなし、認証なし） | オーナー | 🔒 | 未着手 |
| E2 | 価格を 0 円にする。0 円の注文でストアの手数料がかからないことを、ストアの料金ページで確認する | オーナー | 🔒 | 未着手 |
| E3 | ストアの Release に v1.0.0 のファイルをアップロードする: Windows の Setup.exe と zip、macOS の署名・公証済み pkg | オーナー / Windows | 🔒 | 未着手 |
| E4 | ストアページの文を貼る（`PRODUCT_PAGE_JA_EN.md`）。画像は SR-AUDIO 独自の UI スクリーンショットだけを使う（`docs/ui/` から。他社のロゴ・写真は使わない） | オーナー | 🔒 | 下書きあり |
| E5 | ストアページの表示を確認する（文字化け、リンク、非提携表記、ダウンロードできるファイル） | オーナー / Windows | | 未着手 |
| E6 | Go live を申請する（ストアの審査待ち） | オーナー | 🔒 | 未着手 |
| E7 | 0 円で試しに注文して、ダウンロードからインストールまで通ることを確認する | オーナー / Windows | | 未着手 |

## F. 告知

| # | 項目 | 担当 | 印 | 状態 |
|---|---|---|---|---|
| F1 | 告知文を作る（販売ページの文をもとにする。他社の名前を見出しや本文に入れない。「clone」「完全再現」などの語を使わない） | cloud | 🔒 | 下書きあり（`ANNOUNCEMENT_JA_EN.md`、SNS 用の短い版と長い版、日英） |
| F2 | 告知する（SNS、Web サイトなど。どこで告知するかはオーナーが決める） | オーナー | 🔒 | 未着手 |
| F3 | 公開後に Issues を見る（不具合報告フォーム） | cloud / Windows | | — |

## 触らないもの（オーナーの指示）

- `sr-audio.example`（A6 が決まるまで）。LICENSE.md と EULA は 2026-12-13 に確定済み
- タグと Release（オーナーの承認があるまで）
- 音とコード（この準備作業では変更しない）
