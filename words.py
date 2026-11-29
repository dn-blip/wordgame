#!/usr/bin/python3

"""words.py

Generates the words.h header file from the `words` file provided.
For now, it must be run from the source tree.

Use it like this:
    $ ./prep.py
"""

def generate_header(inc_guard, filename, data):
    quoted = ",\n   ".join(f'"{word}"' for word in data)
    lines = [
            f'#ifndef {inc_guard}',
            f'#define {inc_guard}',
            f"#include <stdint.h>\n",
            f"const char *words[{len(data)}] = {{",
            f"  {quoted}",
            "};\n",
            f"unsigned long words_len = {len(data)};\n"
            f"#endif /* {inc_guard} */ \n",
    ]

    lines = "\n".join(lines)
    #print(lines)
    #print(quoted)

    try:
        with open(filename, 'a', encoding='utf-8') as f:
            for line in lines:
                f.write(line)

    except Exception as e:
        print(repr(e))
    pass

try:
    with open("words", 'r', encoding='utf-8') as f:
        raw = f.read()

        lines = raw.splitlines()
        words = []

        for line in lines:
            if len(line) == 6 and str.islower(line) and "'" not in line:
                words.append(line)

        generate_header("WORDS_H", "words.h", words)
except Exception as e:
    print(repr(e))
    exit(1)
