# A reference from a shared script can keep a map script alive. Give each
# include a separate section so the linker can follow those references.
# waitstate in asm/macros/event.inc compares addresses within one section.
# Reset its adjacency marker on both section boundaries.
/[.]include "data\/maps\/.*\/scripts[.]inc"/ {
    split($2, path, "/")
    print ".pushsection map_script_" path[3] ", \"a\", %progbits"
    print ".set _last_implicit_waitstate, . - 1"
    print
    print ".popsection"
    print ".set _last_implicit_waitstate, . - 1"
    next
}
{ print }
