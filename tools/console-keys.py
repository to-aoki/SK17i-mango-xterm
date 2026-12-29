from pathlib import Path
import re
path=Path('drivers/tty/vt/defkeymap.c')
source=path.read_text()
rows={16:'1234567890',30:'-/:;()$@&',44:'!?=+_*#',51:'<>',57:'\t'}
start=source.index('u_short alt_map[')
end=source.index('};',start)
part=source[start:end]
items=list(re.finditer(r'0x[\da-f]{4}',part))
assert len(items)==128
for base,chars in rows.items():
    for i,c in enumerate(chars,base):
        pos=items[i].start()
        part=part[:pos]+f'0x{0xf000+ord(c):04x}'+part[pos+6:]
assert [int(x,16)-0xf000 for x in re.findall('0x[0-9a-f]{4}',part)[16:26]]==list(b'1234567890')
path.write_text(source[:start]+part+source[end:])
