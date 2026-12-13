# SR-ACTIVE v1.0.0 公開チェックリスト（下書き）

**DRAFT — 決定事項が出たら更新します。** この文書は作業の順番と担当を整理するためのもので、法的助言ではありません。

担当: **オーナー** / **Windows**（オーナーの PC の Claude セッション）/ **Mac**（Mac 実機での作業）/ **cloud**（このリポジトリを編集する Claude セッション）
印: 🔒 = オーナーの承認が必要 / 💴 = 費用が発生する可能性あり（契約前にオーナーの承認が必要）

配布ストア名は、公開リポジトリの漏洩チェックの対象語なので、この文書では「配布ストア」と書きます。

## A. 権利・ライセンス

| # | 項目 | 担当 | 印 | 状態 |
|---|---|---|---|---|
| A1 | JUCE のライセンス形態を決める（JUCE の商用ライセンス〔Starter など〕か、AGPLv3 か）。JUCE からの回答を待っている。Starter の上限は、SR-ZONE を含む全収入で直近 12 か月 2 万ドルまで（JUCE 9 EULA 1.2.1。詳しくは LICENSE_option_proprietary.md の表） | オーナー | 🔒 | 回答待ち |
| A2 | A1 に合わせて LICENSE.md を差し替える（案: `docs/release_prep/LICENSE_option_*.md`） | cloud | 🔒 | 未着手 |
| A3 | EULA を確定し、`docs/EULA_DRAFT.txt` を本番の EULA に置き換える（Windows インストーラーの `LicenseFile` と、macOS pkg の `<license>` が参照している） | オーナー → cloud | 🔒 | 未着手 |
| A4 | THIRD_PARTY_NOTICES.md の JUCE の行を、決まったライセンスに合わせて書き換える | cloud | 🔒 | 未着手 |
| A5 | README の「ライセンス」節と、CONTRIBUTING.md（AGPL の場合は CLA の扱い）を更新する | cloud | 🔒 | 未着手 |
| A6 | 公式 URL を決める。`CMakeLists.txt` の `COMPANY_WEBSITE`（今は `sr-audio.example`）を差し替える。プラグインのメタデータが変わるだけで、音は変わらない。差し替え後に CI と pluginval を再実行する | オーナー → cloud | 🔒 | 未着手 |
| A7 | 非提携表記が、マニュアル（日英）、販売ページ、リリースノートの最後に入っていることを確認する | cloud | | 下書きに記載済み |

## B. 品質確認

| # | 項目 | 担当 | 印 | 状態 |
|---|---|---|---|---|
| B1 | main の CI（leak-guard / Windows / macOS、pluginval strictness 10、auval、DSP テスト、state_tests）が全部 success | cloud | | 95828a7 で success |
| B2 | DAW での確認（読み込み、音、BYPASS、プリセット、保存と再読み込み、オートメーション）。確認した DAW 名とバージョンを Test_Report に書く | Windows / Mac | | Windows: オーナーの DAW で試聴済み。Mac: 未検証 |
| B3 | 新しい環境（または VM）でインストールとアンインストールを確認する（Windows の Setup.exe、macOS の pkg） | Windows / Mac | | 未検証 |
| B4 | 通信をしないことを確認する（オフラインで動く、外部への接続がない） | Windows / Mac | | 未検証 |
| B5 | マニュアル（日英）の最終確認（v1.0.0、GAIN、IN / OUT ランプ、プリセット 10 個） | オーナー | 🔒 | 下書き |
| B6 | DEV ビルド（SR-ACTIVE DEV）が配布物に入っていないことを確認する | Windows / Mac | | release.yml は製品版だけをビルドする |

## C. ビルドと署名

| # | 項目 | 担当 | 印 | 状態 |
|---|---|---|---|---|
| C1 | `VERSION` が 1.0.0 であることを確認する | cloud | | 1.0.0 |
| C2 | Apple Developer Program の契約（Developer ID の証明書と公証に必要。年会費あり）。SR-ZONE で使っているアカウントがあれば、それを使う | オーナー | 🔒💴 | 確認待ち |
| C3 | Mac 実機で `installer/macos/build_pkg.sh 1.0.0` を実行し、署名・公証・staple を行う。`spctl -a -vv -t install` と `stapler validate` で確認する | Mac | | 未着手 |
| C4 | Windows のコード署名は v1.0.0 では行わない（証明書が有料のため）。SmartScreen の案内を販売ページと README に載せる（`SMARTSCREEN_GUIDE_JA_EN.md`）。署名するかどうかは今後オーナーが判断する | オーナー | 🔒💴 | 案内文の下書きあり |
| C5 | 配布ファイルの SHA-256 を記録し、リリースノートに載せる | cloud / Windows | | 未着手 |

## D. タグと GitHub の下書き

| # | 項目 | 担当 | 印 | 状態 |
|---|---|---|---|---|
| D1 | `v1.0.0` タグを作って push する（release.yml が GitHub Release の**下書き**を作る） | cloud | 🔒 | 承認待ち |
| D2 | 下書きから Windows の Setup.exe と zip を取り出す。macOS の UNSIGNED zip は配布に使わず、C3 の pkg を使う | Windows | | 未着手 |
| D3 | GitHub Release を公開するかどうかを決める（ライセンスが決まってから判断。公開しない場合は下書きのままにするか、削除する） | オーナー | 🔒 | 判断待ち |
| D4 | run の後に、Actions の artifact が 0 個になっていることを確認する（release.yml は windows / macos の 2 つを 1 日だけ作り、最後のジョブで削除する） | cloud / Windows | | 未着手 |

## E. 配布ストア

| # | 項目 | 担当 | 印 | 状態 |
|---|---|---|---|---|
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
| F1 | 告知文を作る（販売ページの文をもとにする。他社の名前を見出しや本文に入れない。「clone」「完全再現」などの語を使わない） | cloud | 🔒 | 未着手 |
| F2 | 告知する（SNS、Web サイトなど。どこで告知するかはオーナーが決める） | オーナー | 🔒 | 未着手 |
| F3 | 公開後に Issues を見る（不具合報告フォーム） | cloud / Windows | | — |

## 触らないもの（オーナーの指示）

- 本番の LICENSE.md、EULA の本体、`sr-audio.example`（A1〜A3、A6 が決まるまで）
- タグと Release（オーナーの承認があるまで）
- 音とコード（この準備作業では変更しない）
