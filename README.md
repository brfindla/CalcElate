# CalcElate

**CalcElate** is a mathematical CAD program originally written in 1990 by Brian R. Findlay using Borland C v2.0, later updated for Borland C++ v3.1.

It is a command-line math evaluator and line interpreter for DOS — predating most modern scientific calculators and math tools by years.

---

## What it does

CalcElate evaluates mathematical expressions from the command line or interactively:

```
MATH 33.3 + 55 =
MATH
> 20 * log( 33/10.2E2 ) =
> 255.345 =[16]
```

Features include:
- Full expression evaluator with operator precedence
- Interactive line editor with history (up/down arrow), F1 online help
- Macro and constant library system (.LIB files)
- Base conversion (base 2 through 36, including floating point)
- Built-in libraries: Chemistry, Electronics, Unit Conversions
- Scriptable via input/output file redirection (`-I`, `-O` flags)

---

## History

| Version | Date   | Notes |
|---------|--------|-------|
| 1.0     | 5/90   | Initial release |
| 1.1     | 9/90   | Line editor, online help, base conversions, library help |

This codebase is being modernized as part of the RealDarkFactory project — porting from DOS/Borland Turbo C to modern Linux/GCC with POSIX terminal handling.

---

## Repository structure

```
src/          Original Borland Turbo C source files
docs/         MATH.DOC (original manual), LICENSE.DOC, version notes
lib/          Library files: CHEMIST.LIB, CONVERSN.LIB, ELECTRON.LIB
demo/         Demo and test files: QUADRAT, TESTFILE
_archive/     Compiled artifacts (.OBJ, .EXE, .BAK, temp files)
```

---

## Building (modern Linux/GCC)

Modernization in progress. Original source targets DOS with Borland Turbo C.
See `src/` for current porting status.

---

## License

(C) Copyright 1990 Brian R. Findlay. All Rights Reserved.
See `docs/LICENSE.DOC` for original registration terms.
