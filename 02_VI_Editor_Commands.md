# Practical 2: VI Editor Commands

## Opening and Exiting VI

### Open a file:
```bash
vi filename.txt
```

### Open file at specific line:
```bash
vi +10 filename.txt          # Opens at line 10
vi +/pattern filename.txt     # Opens at first occurrence of pattern
```

### Safely exit VI:
```bash
:q          # Quit (only works if no changes made)
:q!         # Quit without saving changes (force quit)
:w          # Write (save) file
:wq         # Write and quit
:x          # Write and quit (same as :wq)
ZZ          # Write and quit (in normal mode, no colon)
:w newname  # Save as new file name
```

---

## VI Modes

1. **Normal Mode** (Command Mode) - Default mode when VI opens
2. **Insert Mode** - For inserting/editing text
3. **Visual Mode** - For selecting text
4. **Command-Line Mode** - For executing commands (starts with `:`)

---

## Enter Insert Mode and Save Text

### Enter Insert Mode:
```
i           # Insert before cursor
I           # Insert at beginning of line
a           # Append after cursor
A           # Append at end of line
o           # Open new line below
O           # Open new line above
```

### Exit Insert Mode:
```
ESC         # Return to Normal mode
```

### Save in Command Mode:
```
:w          # Save file
:w filename # Save as filename
```

---

## Append Text Without Overwriting

### Append commands (enter Insert mode):
```
a           # Append after cursor
A           # Append at end of current line
o           # Append new line below cursor
O           # Append new line above cursor
```

### Replace mode (overwrites):
```
R           # Enter Replace mode (overwrites text)
r           # Replace single character
```

---

## Delete a Line

### Delete commands:
```
dd          # Delete current line
dw          # Delete word
d$          # Delete from cursor to end of line
d^          # Delete from cursor to beginning of line
D           # Delete from cursor to end of line (same as d$)
```

### Delete multiple lines:
```
2dd         # Delete 2 lines
5dd         # Delete 5 lines
d5d         # Delete 5 lines (alternative)
```

### Delete specific lines:
```
:5d         # Delete line 5
:5,10d      # Delete lines 5 through 10
:.,10d      # Delete from current line to line 10
```

### Delete character:
```
x           # Delete character under cursor
X           # Delete character before cursor
```

---

## UNDO / REDO Operations

### Undo:
```
u           # Undo last change
U           # Undo all changes on current line
```

### Redo:
```
Ctrl + r    # Redo (undo the undo)
```

### Repeat last command:
```
.           # Repeat last change
```

---

## Additional Essential VI Commands

## Navigation

### Basic Movement:
```
h           # Move left
j           # Move down
k           # Move up
l           # Move right
```

### Word Movement:
```
w           # Move to beginning of next word
b           # Move to beginning of previous word
e           # Move to end of word
W           # Move to next word (ignoring punctuation)
B           # Move to previous word (ignoring punctuation)
```

### Line Movement:
```
0           # Move to beginning of line
^           # Move to first non-blank character
$           # Move to end of line
gg          # Move to beginning of file
G           # Move to end of file
5G          # Move to line 5
:5          # Move to line 5
```

### Screen Movement:
```
Ctrl + f    # Page forward
Ctrl + b    # Page backward
Ctrl + d    # Half page down
Ctrl + u    # Half page up
H           # Move to top of screen
M           # Move to middle of screen
L           # Move to bottom of screen
```

## Search and Replace

### Search:
```
/pattern    # Search forward for pattern
?pattern    # Search backward for pattern
n           # Repeat search in same direction
N           # Repeat search in opposite direction
*           # Search forward for word under cursor
#           # Search backward for word under cursor
```

### Replace:
```
:s/old/new/         # Replace first occurrence on current line
:s/old/new/g        # Replace all occurrences on current line
:%s/old/new/g       # Replace all occurrences in file
:%s/old/new/gc      # Replace all with confirmation
:5,10s/old/new/g    # Replace in lines 5-10
```

## Copy, Cut, and Paste

### Yank (Copy):
```
yy          # Yank (copy) current line
Y           # Yank current line
yw          # Yank word
y$          # Yank to end of line
5yy         # Yank 5 lines
```

### Paste:
```
p           # Paste after cursor
P           # Paste before cursor
```

### Cut (Delete and copy to buffer):
```
dd          # Cut current line
dw          # Cut word
d$          # Cut to end of line
```

## Visual Mode

### Enter Visual Mode:
```
v           # Character-wise visual mode
V           # Line-wise visual mode
Ctrl + v    # Block-wise visual mode
```

### In Visual Mode:
```
d           # Delete selection
y           # Yank (copy) selection
c           # Change selection
>           # Indent right
<           # Indent left
```

## File Operations

### Working with multiple files:
```
:e filename     # Edit another file
:n              # Next file
:prev           # Previous file
:split          # Split window horizontally
:vsplit         # Split window vertically
Ctrl + w w      # Switch between windows
:tabe filename  # Open file in new tab
gt              # Next tab
gT              # Previous tab
```

## Advanced Commands

### Line Numbers:
```
:set number     # Show line numbers
:set nu         # Show line numbers (short)
:set nonumber   # Hide line numbers
:set nonu       # Hide line numbers (short)
```

### Auto-indentation:
```
:set autoindent     # Enable auto-indent
:set ai             # Enable auto-indent (short)
:set noautoindent   # Disable auto-indent
```

### Syntax Highlighting:
```
:syntax on      # Enable syntax highlighting
:syntax off     # Disable syntax highlighting
```

### Show/Hide special characters:
```
:set list       # Show invisible characters
:set nolist     # Hide invisible characters
```

### Case sensitivity in search:
```
:set ignorecase     # Ignore case in search
:set ic             # Ignore case (short)
:set noignorecase   # Case-sensitive search
```

## Miscellaneous

### Execute shell commands:
```
:!command       # Execute shell command
:!ls            # List files
:!pwd           # Show current directory
:r !command     # Read output of command into file
```

### Mark positions:
```
ma              # Mark current position as 'a'
'a              # Jump to mark 'a'
``              # Jump to previous position
```

### Join lines:
```
J               # Join current line with next line
3J              # Join next 3 lines
```

### Change case:
```
~               # Toggle case of character
guu             # Change line to lowercase
gUU             # Change line to uppercase
```

### Macros:
```
qa              # Start recording macro in register 'a'
q               # Stop recording
@a              # Play macro from register 'a'
@@              # Repeat last macro
```

---

## Quick Reference Card

| Command | Description |
|---------|-------------|
| `i` | Insert mode |
| `ESC` | Normal mode |
| `:w` | Save |
| `:q` | Quit |
| `:wq` | Save and quit |
| `:q!` | Quit without saving |
| `dd` | Delete line |
| `u` | Undo |
| `Ctrl+r` | Redo |
| `yy` | Copy line |
| `p` | Paste |
| `/pattern` | Search |
| `:%s/old/new/g` | Replace all |
| `gg` | Go to start |
| `G` | Go to end |
| `:set number` | Show line numbers |
