#!/usr/bin/env bash
# 公開リポジトリ用の流出チェック（Codex 47 の指摘を反映）。
# 秘密情報・有料製品専用コード・個人情報が、今のファイルと（--history なら）全履歴の全ファイルに無いか調べる。
# 見つかった「ファイル名」だけを表示し、中身（秘密そのもの）はログに出さない。見つかったら終了コード 1。
# 使い方: 対象リポジトリのフォルダで  bash ci/leak_guard.sh [--history]
set -u
# 一般的な秘密の形だけをここに書く。製品名・Team ID などの非公開の語は、公開リポジトリに書かず
# 環境変数 LEAK_GUARD_EXTRA（GitHub Actions では Repository secret）で渡す（Codex 48 / Gemini 指摘）
PATTERNS='BEGIN (RSA |EC |OPENSSH |ENCRYPTED )?PRIVATE KEY|ghp_[A-Za-z0-9]{30,}|github_pat_[A-Za-z0-9_]{30,}|AKIA[0-9A-Z]{16}|sk_live_[A-Za-z0-9]{10,}|xox[bpas]-[A-Za-z0-9-]{10,}|@icloud[.]com|@gmail[.]com'
[ -n "${LEAK_GUARD_EXTRA:-}" ] && PATTERNS="$PATTERNS|$LEAK_GUARD_EXTRA"
FORBIDDEN_FILES='(^|/)(Licensing[.](cpp|h)|[^/]*[.](p12|pem|key|mobileprovision)|[.]env|credentials[.]json|[^/]*_private[.][^/]*)$'
SELF='leak_guard.sh'
fail=0

# 上流のライセンス文書（例: 著作権表示に作者のメールアドレスがある MIT ライセンス）は、文言を変えられない。
# licenses/JUCE_SOURCES.txt（1 行に「licenses/ 内のファイル名 <空白> JUCE 内のパス」）に載っているファイルだけを、
# 中身のスキャンから外す。これらは ci/check_licenses.sh が、取得した JUCE の原本と 1 バイトずつ一致することを確かめている。
#  - ディレクトリ全体は外さない（licenses/ に別のファイルを置けば、今までどおりスキャンされる）
#  - ファイル名のチェック（.p12 など）は外さない
#  - 履歴では、パスではなく中身で判定する: 今の HEAD のその文書と同じ blob だけを外す（過去の別の中身はスキャンする）
UPSTREAM_LIST='licenses/JUCE_SOURCES.txt'
EXCLUDE=(); ALLOWED_BLOBS=''
if [ -f "$UPSTREAM_LIST" ]; then
  while read -r dst _; do
    case "$dst" in ''|*/*|.*) continue ;; esac            # ファイル名だけを受け付ける（パスや隠しファイルは無視）
    EXCLUDE+=(":!licenses/$dst")
    b=$(git rev-parse -q --verify "HEAD:licenses/$dst" 2>/dev/null) && ALLOWED_BLOBS="$ALLOWED_BLOBS $b"
  done < "$UPSTREAM_LIST"
fi

check_names() {  # 引数のファイル（NUL 区切りのファイル名）を調べる。親シェルで呼ぶので fail が残る
  local hits; hits=$(tr '\0' '\n' < "$1" | grep -E -i "$FORBIDDEN_FILES" | sort -u)
  [ -n "$hits" ] && { echo "NG: 公開してはいけないファイル名:"; echo "$hits"; fail=1; }
  return 0
}
# 公開してよいと承認された連絡先（SR-AUDIO 公式のお問い合わせ用アドレス。オーナー承認 2026-12-17）。
# この 1 件だけを、調べる前に取り除く。ほかの @gmail.com などは今までどおり NG にする。
PUBLIC_CONTACTS='officialsraudio9@gmail[.]com'
strip_public() { sed -E "s/(^|[^A-Za-z0-9._%+-])($PUBLIC_CONTACTS)/\\1/g"; }
TMP=$(mktemp); trap 'rm -f "$TMP"' EXIT

echo "== 今のファイル"
git ls-files -z > "$TMP" || { echo "ERROR: ls-files 失敗"; exit 2; }
check_names "$TMP"
cand=$(git grep -l -I -E "$PATTERNS" -- . ":!ci/$SELF" ":!tools/$SELF" ${EXCLUDE[@]+"${EXCLUDE[@]}"} 2>/dev/null); rc=$?
[ $rc -gt 1 ] && { echo "ERROR: git grep 失敗"; exit 2; }
hits=''
while IFS= read -r f; do
  [ -z "$f" ] && continue
  strip_public < "$f" | LC_ALL=C grep -q -I -E "$PATTERNS" && hits="$hits$f"$'\n'
done <<< "$cand"
hits=${hits%$'\n'}
[ -n "$hits" ] && { echo "NG: 秘密・非公開の文字列を含むファイル:"; echo "$hits"; fail=1; }

if [ "${1:-}" = "--history" ]; then
  echo "== 全履歴（到達できる全コミットの全ファイル）"
  objs=$(git rev-list --all --objects) || { echo "ERROR: rev-list 失敗"; exit 2; }
  # 全コミットのツリーの全パス（同じ中身が使い回されていてもパスごとに見る）
  : > "$TMP"
  for c in $(git rev-list --all); do git ls-tree -r -z --name-only "$c" >> "$TMP" || { echo "ERROR: ls-tree 失敗"; exit 2; }; done
  check_names "$TMP"
  # 中身: 重複しないファイル（blob）ごとに 1 回だけ調べる
  while read -r sha path; do
    [ -z "$path" ] && continue
    [ "$path" = "ci/$SELF" ] || [ "$path" = "tools/$SELF" ] && continue
    [ "$(git cat-file -t "$sha")" = blob ] || continue
    case " $ALLOWED_BLOBS " in *" $sha "*) continue ;; esac   # 今の上流ライセンス文書と同じ中身
    if git cat-file -p "$sha" | strip_public | LC_ALL=C grep -q -I -E "$PATTERNS"; then
      echo "NG: 履歴の中のファイル: $path（blob ${sha:0:10}）"; fail=1
    fi
  done < <(printf '%s\n' "$objs" | awk 'NF>1' | sort -u -k1,1)
fi
[ $fail = 0 ] && echo "LEAK GUARD: OK" || echo "LEAK GUARD: FAILED"
exit $fail
