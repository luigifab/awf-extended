# Made with ChatGPT and Copilot and fixed by Claude Opus 5.5
# Licensed under the MIT License
_awf_qt7_complete() {
	local cur prev opts all_opts single_opts
	COMPREPLY=()
	cur="${COMP_WORDS[COMP_CWORD]}"
	prev="${COMP_WORDS[COMP_CWORD-1]}"

	all_opts=(-h --help -v --version -l --list -t --theme -s --screenshot --ltr --rtl -stylesheet --stylesheet -reverse --reverse)
	single_opts=(-h --help -v --version -l --list)
	declare -A opt_aliases=(
		[-h]=--help
		[--help]=-h
		[-v]=--version
		[--version]=-v
		[-l]=--list
		[--list]=-l
		[-t]=--theme
		[--theme]=-t
		[-s]=--screenshot
		[--screenshot]=-s
		[-stylesheet]=--stylesheet
		[--stylesheet]=-stylesheet
		[-reverse]=--reverse
		[--reverse]=-reverse
	)

	case "$prev" in
		-h|--help|-v|--version|-l|--list)
			return 1 # stop
			;;
		-s|--screenshot)
			compopt -o filenames
			local dir
			while IFS= read -r dir; do
				COMPREPLY+=("$dir")
			done < <(compgen -d -- "${2//\\/}")
			return 0
			;;
		-t|--theme)
			local theme
			while IFS= read -r theme; do
				if [[ "$theme" == "${2//\\/}"* ]]; then
					if [[ "$cur" == [\"\']* ]]; then
						COMPREPLY+=("$theme")
					else
						COMPREPLY+=("$(printf '%q' "$theme")")
					fi
				fi
			done < <(awf-qt7 -l 2>/dev/null)
			return 0
			;;
		-stylesheet|--stylesheet)
			compopt -o filenames
			local entry
			while IFS= read -r entry; do
				COMPREPLY+=("$entry")
			done < <({
				compgen -d -- "${2//\\/}"
				compgen -f -- "${2//\\/}" | grep '\.qss$'
			} | sort -u)
			return 0
			;;
	esac

	local used=()
	for ((i = 1; i < COMP_CWORD; i++)); do
		local word="${COMP_WORDS[$i]}"
		if [[ "$word" == -* ]]; then
			used+=("$word")
			[[ -n "${opt_aliases[$word]}" ]] && used+=("${opt_aliases[$word]}")

			case "$word" in
				--rtl)
					used+=(--ltr --reverse -reverse)
					;;
				--ltr)
					used+=(--rtl --reverse -reverse)
					;;
				--reverse|-reverse)
					used+=(--rtl --ltr)
					;;
			esac
		fi
	done

	local hide_single_use=false
	for word in "${used[@]}"; do
		case "$word" in
			-t|--theme|-s|--screenshot|--ltr|--rtl|-stylesheet|--stylesheet|-reverse|--reverse)
				hide_single_use=true
				break
				;;
		esac
	done

	local remaining_opts=()
	for opt in "${all_opts[@]}"; do
		local skip=false
		for u in "${used[@]}"; do
			[[ "$opt" == "$u" ]] && skip=true && break
		done
		if $hide_single_use; then
			for su in "${single_opts[@]}"; do
				[[ "$opt" == "$su" ]] && skip=true && break
			done
		fi
		$skip || remaining_opts+=("$opt")
	done

	opts=${remaining_opts[*]}
	COMPREPLY=($(compgen -W "$opts" -- "$cur"))
}
complete -F _awf_qt7_complete awf-qt7