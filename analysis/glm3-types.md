<tool_call>exec<arg_key>cmd</arg_key><arg_value>python3 -c "
data = open('extracted/BBB.DAT', 'rb').read()
print('File size:', len(data))

# Find valid sections
valid_sections = [b'[GRAPH_LOAD]', b'[GRAPH]', b'[TERRAIN]', b'[MOVE]', b'[MAPS]', b'[CONST]', b'[STRINGS]', b'[HOTSPOT]', b'[TALK]', b'[TYPES]', b'[FONT]', b'[CREDITS_INFO]']

for sec in valid_sections:
    idx = data.find(sec)
    if idx != -1:
        print(f'{sec.decode()}: offset 0x{idx:06x}')
"
</arg_value></tool_call>