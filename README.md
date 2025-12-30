![Logo](assets/logo.svg)

# Fusion Meta-Build System

### Hello there

This is an Meta-Build System (like CMake) that is secure for building projects,
it uses Ninja, so performance depends on your hardware

it doesn't have a cache system, so it will recompile every time you build
that may be slow for big projects, but is more secure for the final build
and could be more simple to avoid corruption on linking or changing of files

and has a "sandbox" dir with the name ".Fson", that isolates the new builds
so the binary that is out of there is secure, and can't be lost for bad building
is almost like a "backup" 

it´s not fully complete, but its functional at least