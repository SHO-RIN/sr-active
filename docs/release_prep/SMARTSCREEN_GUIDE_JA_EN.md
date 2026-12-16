# Windows SmartScreen の案内（下書き / DRAFT）

v1.0.0 の Windows 版は、コード署名をしない予定です（証明書が有料のため。署名するかどうかはオーナーが判断します）。そのため、Setup.exe を初めて実行すると、Windows SmartScreen の警告が出ます。

## どこに載せるか

- **SmartScreen の警告は、インストーラーが起動する前に出ます。** そのため、インストーラーの画面の中に案内を書いても、警告が出た時点では読めません。案内は、ダウンロードする前に読める場所に載せます。
  - 配布ストアの商品ページ（`PRODUCT_PAGE_JA_EN.md` の「インストール方法」と「よくある質問」に、すでに入れています）
  - GitHub の README（下の「README 用の文」）
  - リリースノート（`RELEASE_NOTES_v1.0.0.md` の「既知の制限」に、すでに入れています）
- インストーラーの中では、マニュアルの「インストール」節にも同じ説明を入れます（下の「マニュアル用の文」）。インストール後にマニュアルを開いた人や、再インストールする人向けです。
- **反映済み（2026-12-16）:** README（日英、「ライセンス」節の前）とマニュアル（日英、「インストール」節）に入れました。下の文は元の下書きです。

---

## README 用の文（日本語）

### Windows で「PC が保護されました」と表示される場合

SR-ACTIVE の Windows 版インストーラーには、コード署名をしていません。そのため、初めて実行すると、Windows SmartScreen が次のような画面を表示することがあります。

> Windows によって PC が保護されました
> Microsoft Defender SmartScreen は認識されないアプリの起動を停止しました。

次の手順で進めてください。

1. 画面の「**詳細情報**」をクリックします。
2. 「アプリ: SR-ACTIVE_1.0.0_Windows_Setup.exe」と表示されたことを確認します。
3. 「**実行**」をクリックします。

ファイルは、公式の配布ページからダウンロードしたものだけを実行してください。心配な場合は、配布ページに載っている SHA-256 と、ダウンロードしたファイルの値が同じか確認できます。PowerShell で次のように実行します。

```powershell
Get-FileHash .\SR-ACTIVE_1.0.0_Windows_Setup.exe -Algorithm SHA256
```

**zip を使う場合:** 展開する前に、zip を右クリック →「プロパティ」→ 下の方にある「**許可する**」にチェック →「OK」を押してください。そのあとで展開します。こうしないと、展開したファイルにも「インターネットから来たファイル」の印が残ることがあります。

---

## README 用の文（English）

### If Windows says "Windows protected your PC"

The SR-ACTIVE Windows installer is not code-signed. The first time you run it, Windows SmartScreen may show this screen:

> Windows protected your PC
> Microsoft Defender SmartScreen prevented an unrecognized app from starting.

To continue:

1. Click "**More info**".
2. Check that it says "App: SR-ACTIVE_1.0.0_Windows_Setup.exe".
3. Click "**Run anyway**".

Only run files downloaded from the official download page. To check a download, compare its SHA-256 with the value on the download page. In PowerShell:

```powershell
Get-FileHash .\SR-ACTIVE_1.0.0_Windows_Setup.exe -Algorithm SHA256
```

**Using the zip:** before unzipping, right-click the zip → "Properties" → tick "**Unblock**" near the bottom → "OK". Then unzip it. Otherwise the unzipped files may keep the "came from the internet" mark.

---

## マニュアル用の文（Manual_JA.md の「インストール」節に追加）

- **Windows で「PC が保護されました」と表示された場合**: インストーラーにコード署名をしていないためです。「詳細情報」→「実行」で進めてください。

## Manual text (add to "Installation" in Manual_EN.md)

- **If Windows says "Windows protected your PC"**: this appears because the installer is not code-signed. Click "More info", then "Run anyway".
