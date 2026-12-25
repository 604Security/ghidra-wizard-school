---
name: wizard-setup
description: Check and fix the setup for Ghidra Wizard School (Java, Ghidra, the game, the Ghidra MCP connection). Use when the parent asks to set up, install or troubleshoot the game, Ghidra or the MCP.
---

# Wizard setup

> **Security notice:** the security of this project has not been assessed. It has had no
> security review, audit or penetration test. Use it at your own risk, and do not rely on it
> where security matters.

You are helping a parent who is new to Ghidra. Follow `docs/setup.md`. Never open `src/`, `tests/` or `spoilers/`,
and never mention a puzzle answer: the child may be watching.

1. Check, without changing anything:
   - `java -version` is 21 or newer.
   - Ghidra: look for a `ghidraRun` in the usual places (home, ~/tools, /opt), or ask where it is.
   - The game: `cd game && sha256sum -c SHA256SUMS`, then `./game/year1 --version`.
   - MCP: `ghidra-mcp --help` works, and the `get_program_info` tool of the `ghidra` server answers.
2. Show a short list: what works, what is missing, and the one next step.
3. Ask before you install, download or change anything. Get Ghidra and GhidraMCP only from the official release
   pages linked in `docs/setup.md`.
4. Clicks inside Ghidra are the parent's to do. Give them one at a time and wait.
5. If the MCP does not answer, check in this order: Ghidra is open, year1 is open in the CodeBrowser window,
   GhidraMCPPlugin is ticked under File, Configure, Developer, and Claude Code was restarted in this folder.
6. If Ghidra will not start and says "Multiple modules collided", GhidraMCP is installed twice. Show both folders
   and ask before removing one.
7. Finish when `get_program_info` shows year1. Tell them to type `/professor` when they are ready to play.
