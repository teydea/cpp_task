Run from the `word_translation` directory with `data/text.txt data/dictionary.txt`.
The third argument is optional: `n`/`nothing`, `a`/`add`, or `f`/`find`.

| Input | Mode | Expected behavior |
| --- | --- | --- |
| `text.txt`, `dictionary.txt` | `n` | Existing words translate; unknown words are omitted |
| `text.txt`, `dictionary.txt` | `a` | Unknown words get `_DYN` and appear in NEW DICT |
| `text.txt`, `dictionary.txt` | `f` | Unknown words use the closest Levenshtein match with `_FND` |
| `tie_text.txt`, `tie_dictionary.txt` | `f` | `hat` matches `bat` before `cat` (equal distance, alphabetic tie break) |
| `text.txt`, `bad_dictionary.txt` | `n` | Error: missing value for `broken` |

Keys are case folded for ASCII words; values can contain spaces. Punctuation is
part of a token, and whitespace in the output is normalized to single spaces.
