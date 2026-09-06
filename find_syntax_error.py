#!/usr/bin/env python3
"""
Scanne tous les fichiers .c/.h d'un dossier pour trouver ceux qui ont
des accolades {}, parentheses (), crochets [] ou directives #if/#endif
mal equilibres. Utile pour trouver la source d'une erreur de compilation
du style "expected expression at end of input".

Usage:
    python3 find_syntax_error.py /chemin/vers/ton/projet
    (ou juste "python3 find_syntax_error.py" pour scanner le dossier courant)
"""
import sys
import os
import re

def _blank(segment):
    # Remplace tout par des espaces SAUF les retours a la ligne,
    # pour que les numeros de ligne restent corrects ensuite.
    return ''.join(ch if ch == '\n' else ' ' for ch in segment)

def strip_comments_and_strings(s):
    """Retourne une chaine de MEME LONGUEUR que s (donc mêmes positions/
    lignes), avec le contenu des commentaires et chaines remplace par des
    espaces (les retours a la ligne sont conserves)."""
    n = len(s)
    out = list(s)
    issues = []
    i = 0
    while i < n:
        c = s[i]
        if c == '/' and i + 1 < n and s[i+1] == '*':
            end = s.find('*/', i + 2)
            if end == -1:
                issues.append(('COMMENTAIRE_BLOC_NON_FERME', i))
                out[i:n] = _blank(s[i:n])
                break
            out[i:end+2] = _blank(s[i:end+2])
            i = end + 2
            continue
        if c == '/' and i + 1 < n and s[i+1] == '/':
            end = s.find('\n', i)
            end = n if end == -1 else end
            out[i:end] = _blank(s[i:end])
            i = end
            continue
        if c == '"':
            j = i + 1
            while j < n and s[j] != '"':
                j += 2 if s[j] == '\\' else 1
            if j >= n:
                issues.append(('CHAINE_NON_FERMEE', i))
                out[i:n] = _blank(s[i:n])
                break
            out[i:j+1] = _blank(s[i:j+1])
            i = j + 1
            continue
        if c == "'":
            j = i + 1
            while j < n and s[j] != "'":
                j += 2 if s[j] == '\\' else 1
            if j >= n:
                issues.append(('CARACTERE_NON_FERME', i))
                out[i:n] = _blank(s[i:n])
                break
            out[i:j+1] = _blank(s[i:j+1])
            i = j + 1
            continue
        i += 1
    return ''.join(out), issues

def check_brackets(clean, open_ch, close_ch, problems):
    stack = []
    for idx, ch in enumerate(clean):
        if ch == open_ch:
            stack.append(idx)
        elif ch == close_ch:
            if stack:
                stack.pop()
            else:
                line = clean[:idx].count('\n') + 1
                problems.append(f"  '{close_ch}' en trop (sans ouverture) a la ligne {line}")
    for idx in stack:
        line = clean[:idx].count('\n') + 1
        problems.append(f"  '{open_ch}' jamais fermee, ouverte a la ligne {line}")

def check_directives(lines, problems):
    directive_re = re.compile(r'^\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b')
    stack = []
    for i, line in enumerate(lines, 1):
        m = directive_re.match(line)
        if not m:
            continue
        kw = m.group(1)
        if kw in ('if', 'ifdef', 'ifndef'):
            stack.append(i)
        elif kw == 'endif':
            if stack:
                stack.pop()
            else:
                problems.append(f"  #endif en trop a la ligne {i} (aucun #if correspondant)")
    for ln in stack:
        problems.append(f"  #if/#ifdef/#ifndef jamais ferme par un #endif, ouvert a la ligne {ln}")

def check_file(path):
    try:
        with open(path, 'r', encoding='utf-8', errors='replace') as f:
            src = f.read()
    except Exception as e:
        return [f"  Impossible de lire le fichier: {e}"]

    problems = []
    clean, issues = strip_comments_and_strings(src)
    for tag, pos in issues:
        line = src[:pos].count('\n') + 1
        problems.append(f"  {tag} a partir de la ligne {line}")

    check_brackets(clean, '{', '}', problems)
    check_brackets(clean, '(', ')', problems)
    check_brackets(clean, '[', ']', problems)
    check_directives(src.splitlines(), problems)
    return problems

def main():
    root = sys.argv[1] if len(sys.argv) > 1 else '.'
    found_any = False
    for dirpath, dirnames, filenames in os.walk(root):
        dirnames[:] = [d for d in dirnames if d not in ('.git', 'build', 'node_modules')]
        for fname in filenames:
            if fname.endswith(('.c', '.h')):
                fpath = os.path.join(dirpath, fname)
                problems = check_file(fpath)
                if problems:
                    found_any = True
                    print(f"\n=== {fpath} ===")
                    for p in problems:
                        print(p)
    if not found_any:
        print("Aucun desequilibre trouve dans les fichiers .c/.h scannes.")

if __name__ == '__main__':
    main()
