#!/bin/bash
# Made by Claude Opus 5.6
# Send a mail with the list of packages (see .github/workflows/linux.yml)

cd "$(dirname "$0")" || exit 1
run=$GITHUB_REPOSITORY/actions/runs/$GITHUB_RUN_ID

{
	echo "From: <$MAIL_TO>"
	echo "To: <$MAIL_TO>"
	echo "Date: $(date -R)"
	echo "Subject: $GITHUB_REPOSITORY nightly ($RESULT)"
	echo "MIME-Version: 1.0"
	echo "Content-Type: text/html; charset=utf-8"
	echo ""
	echo "<p><a href=\"https://github.com/$run\">https://github.com/$run</a></p>"
	gh api --paginate "repos/$run/artifacts?per_page=100" --jq '.artifacts[] | "\(.name) \(.id)"' | sort -V | while read name id; do
		echo "<a href=\"https://github.com/$run/artifacts/$id\">$name</a><br>"
	done
} > /tmp/mail.txt

curl -sS --crlf --ssl-reqd --url "$SMTP_URL" --user "$SMTP_USER" --mail-from "$MAIL_TO" --mail-rcpt "$MAIL_TO" --upload-file /tmp/mail.txt
