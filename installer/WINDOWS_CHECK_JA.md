# SR-ACTIVE：Windowsでの確認手順

対象：Windows 10/11（x64）、Cubase などの VST3 対応 DAW。開発ツールは不要です。

## ① 配置
1. DAW を終了する。
2. ZIP を右クリック →「すべて展開」。
3. `release` の中の `SR-ACTIVE.vst3` **フォルダーごと** コピーし、`C:\Program Files\Common Files\VST3` に貼り付ける（管理者確認が出たら「続行」）。
   正しい配置: `C:\Program Files\Common Files\VST3\SR-ACTIVE.vst3\Contents\x86_64-win\SR-ACTIVE.vst3`

## ② DAWで確認（Cubase の例）
1. Cubase を起動 → Studio → VST プラグインマネージャーで「SR-AUDIO / SR-ACTIVE」があるか確認（なければ再スキャン）。
2. ベースの DI トラックのインサートに SR-ACTIVE を挿し、再生する。
3. 確認してほしいこと:
   - 画面が表示される／ウィンドウ右下で拡大縮小できる
   - BASS・TREBLE・VOLUME で音が変わる、ダブルクリックで 0 に戻る
   - BYPASS で原音に戻る（ノイズが出ない）
   - プリセットの切り替え
   - プロジェクトを保存 → Cubase 再起動 → 設定が戻る
4. `dev` フォルダーの `SR-ACTIVE DEV.vst3` も同じ場所に置けます（製品版と並べて使えます）。DAW では「SR-ACTIVE DEV」と表示され、右下の「v1.0.0」をクリックすると Prototype A/B と内部 MID の切り替えパネルが出ます。**A/B の聴き比べはこちらで行ってください。**

## 注意
- 署名なしの開発ビルドです。Windows の警告が出ることがあります。
