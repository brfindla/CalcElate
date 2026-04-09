.AUTODEPEND

#		*Translator Definitions*
CC = bcc +MATH.CFG
TASM = F:\LANG\BC31\BIN\TASM
TLIB = tlib
TLINK = tlink
LIBPATH = F:\LANG\BC31\LIB
INCLUDEPATH = F:\LANG\BC31\INCLUDE


#		*Implicit Rules*
.c.obj:
  $(CC) -c {$< }

.cpp.obj:
  $(CC) -c {$< }

#		*List Macros*


EXE_dependencies =  \
 control.obj \
 editor.obj \
 error.obj \
 lexical.obj \
 non_ansi.obj \
 parser.obj \
 ringbuff.obj \
 semantic.obj \
 stack.obj \
 util.obj

#		*Explicit Rules*
math.exe: math.cfg $(EXE_dependencies)
  $(TLINK) /v/x/c/P-/L$(LIBPATH) @&&|
c0h.obj+
control.obj+
editor.obj+
error.obj+
lexical.obj+
non_ansi.obj+
parser.obj+
ringbuff.obj+
semantic.obj+
stack.obj+
util.obj
math
		# no map file
emu.lib+
mathh.lib+
ch.lib
|


#		*Individual File Dependencies*
control.obj: math.cfg control.c 

editor.obj: math.cfg editor.c 

error.obj: math.cfg error.c 

lexical.obj: math.cfg lexical.c 

non_ansi.obj: math.cfg non_ansi.c 

parser.obj: math.cfg parser.c 

ringbuff.obj: math.cfg ringbuff.c 

semantic.obj: math.cfg semantic.c 

stack.obj: math.cfg stack.c 

util.obj: math.cfg util.c 

#		*Compiler Configuration File*
math.cfg: math.mak
  copy &&|
-mh
-3
-N
-v
-G
-O
-Og
-Oe
-Om
-Ov
-Ol
-Ob
-Op
-Oi
-Z
-k-
-vi-
-wamb
-wamp
-wasm
-wpro
-wdef
-wnod
-wstv
-wuse
-weas
-wpre
-I$(INCLUDEPATH)
-L$(LIBPATH)
| math.cfg


