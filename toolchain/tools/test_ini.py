# Temporarily sets the user's Oblivion.ini for a test run (windowed 1280x720, iMaxFPS, bFPSLog=1), or restores it.
#   python -I test_ini.py apply <maxfps> [Section:key=value ...]   backs up Oblivion.ini once, writes test values
#   python -I test_ini.py restore                                  restores the original byte-for-byte
import os, re, shutil, sys

DOCS = os.path.join(os.environ['USERPROFILE'], 'Documents', 'My Games', 'Oblivion')
INI = os.path.join(DOCS, 'Oblivion.ini')
BACKUP = INI + '.decomp-test-backup'


def set_key(text, section, key, value):
    lines = text.split('\r\n')
    sec_idx = next((i for i, l in enumerate(lines) if l.strip().lower() == f'[{section.lower()}]'), None)
    if sec_idx is None:
        lines += [f'[{section}]', f'{key}={value}']
        return '\r\n'.join(lines)
    end = next((i for i in range(sec_idx + 1, len(lines)) if lines[i].startswith('[')), len(lines))
    for i in range(sec_idx + 1, end):
        if re.match(rf'\s*{re.escape(key)}\s*=', lines[i], re.I):
            lines[i] = f'{key}={value}'
            return '\r\n'.join(lines)
    lines.insert(sec_idx + 1, f'{key}={value}')
    return '\r\n'.join(lines)


if __name__ == '__main__' and sys.argv[1] == 'apply':
    if not os.path.exists(BACKUP):
        shutil.copy2(INI, BACKUP)
    text = open(BACKUP, 'rb').read().decode('latin-1').replace('\r\n', '\n').replace('\n', '\r\n')
    for section, key, value in [('Display', 'bFull Screen', '0'), ('Display', 'iSize W', '1280'),
                                ('Display', 'iSize H', '720'), ('Display', 'iMaxFPS', sys.argv[2]),
                                ('General', 'bFPSLog', '1')]:
        text = set_key(text, section, key, value)
    for extra in sys.argv[3:]:
        sk, value = extra.split('=', 1)
        section, key = sk.split(':', 1)
        text = set_key(text, section, key, value)
    open(INI, 'wb').write(text.encode('latin-1'))
    print('applied test ini (iMaxFPS=%s)' % sys.argv[2])
elif __name__ == '__main__' and sys.argv[1] == 'restore':
    if os.path.exists(BACKUP):
        shutil.copy2(BACKUP, INI)
        os.remove(BACKUP)
        print('restored original Oblivion.ini (%d bytes)' % os.path.getsize(INI))
    else:
        print('no backup to restore')
