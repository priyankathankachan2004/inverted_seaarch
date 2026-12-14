# Inverted Search

Description
The Inverted Search project is a C-based indexing and lookup utility that builds an inverted index across `.txt` files using a 27-bucket hash table (`a`–`z` plus non-alphabetic characters) with main word nodes (`m_list`) and per-file occurrence sub-nodes (`s_list`). It provides an interactive menu to create, display, search, save, and reload word databases.

Key Features:
* Validates `.txt` input files for existence, non-empty size, and duplicates.
* Indexes lowercase words into a 27-bucket hash table with file and word counts.
* Searches words case-insensitively by jumping directly to the matching bucket.
* Displays the index in a formatted table of index, word, file count, file name, and word count.
* Saves and reloads `.txt` backup files (`#index;word;file_count;file;count;#`) without duplicating file entries.
