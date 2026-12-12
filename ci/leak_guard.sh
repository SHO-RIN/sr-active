#!/usr/bin/env bash
# 公開リポジトリ用の流出チェック（Codex 47 の指摘を反映）。
# 秘密情報・有料製品専用コード・個人情報が、今のファイルと（--history なら）全履歴の全ファイルに無いか調べる。
# 見つかった「ファイル名」だけを表示し、中身（秘密そのもの）はログに出さない。見つかったら終了コード 1。
# 使い方: 対象リポジトリのフォルダで  bash ci/leak_guard.sh [--history]
set -u
PATTERNS='BEGIN (RSA |EC |OPENSSH |ENCRYPTED )?PRIVATE KEY|ghp_[A-Za-z0-9]{30,}|github_pat_[A-Za-z0-9_]{30,}|AKIA[0-9A-Z]{16}|sk_live_[A-Za-z0-9]{10,}|xox[bpas]-[A-Za-z0-9-]{10,}|[Mm]oonbase|SRZ_LICENSING|ActivationConfig|P8BDAHXYS4|@icloud[.]com|@gmail[.]com'
FORBIDDEN_FILES='(^|/)(Licensing[.](cpp|h)|[^/]*[.](p12|pem|key|mobileprovision)|[.]env|credentials[.]json|[^/]*_private[.][^/]*)$'
SELF='leak_guard.sh'
fail=0

check_names() {  # stdin: NUL 区切りのファイル名
  local hits; hits=$(tr '\0' '\n' | grep -E -i "$FORBIDDEN_FILES" | sort -u)
  [ -n "$hits" ] && { echo "NG: 公開してはいけないファイル名:"; echo "$hits"; fail=1; }
}

echo "== 今のファイル"
git ls-files -z | check_names
hits=$(git grep -l -I -E "$PATTERNS" -- . ":!*$SELF" 2>/dev/null); rc=$?
[ $rc -gt 1 ] && { echo "ERROR: git grep 失敗"; exit 2; }
[ -n "$hits" ] && { echo "NG: 秘密・非公開の文字列を含むファイル:"; echo "$hits"; fail=1; }

if [ "${1:-}" = "--history" ]; then
  echo "== 全履歴（到達できる全コミットの全ファイル）"
  objs=$(git rev-list --all --objects) || { echo "ERROR: rev-list 失敗"; exit 2; }
  printf '%s\n' "$objs" | awk 'NF>1{ $1=""; sub(/^ /,""); printf "%s%c", $0, 0 }' | check_names
  # 中身: 重複しないファイル（blob）ごとに 1 回だけ調べる
  while read -r sha path; do
    [ -z "$path" ] && continue
    case "$path" in *"$SELF") continue;; esac
    [ "$(git cat-file -t "$sha")" = blob ] || continue
    if git cat-file -p "$sha" | LC_ALL=C grep -q -I -E "$PATTERNS"; then
      echo "NG: 履歴の中のファイル: $path（blob ${sha:0:10}）"; fail=1
    fi
  done < <(printf '%s\n' "$objs" | awk 'NF>1' | sort -u -k1,1)
fi
[ $fail = 0 ] && echo "LEAK GUARD: OK" || echo "LEAK GUARD: FAILED"
exit $fail
