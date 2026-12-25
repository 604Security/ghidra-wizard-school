# Setup, for the parent

> **Security notice:** the security of this project has not been assessed. It has had no
> security review, audit or penetration test. Use it at your own risk, and do not rely on it
> where security matters.

Allow about half an hour the first time. If you use Claude Code, run `claude` in this folder and type
`/wizard-setup`: it checks these steps for you.

## 1. Ghidra

1. Install a 64-bit JDK, version 21 or newer.
2. Download Ghidra from its [releases page](https://github.com/NationalSecurityAgency/ghidra/releases), unzip it,
   and start it with `./ghidraRun`.
3. Choose File, New Project, Non-Shared Project. Pick a folder and call it wizard-school.
4. Choose File, Import File, pick `game/year1` and press OK twice.
5. Double-click year1. When Ghidra offers to analyze it, choose Yes, then Analyze.

## 2. The game

Run `./game/year1` in a terminal next to Ghidra. No terminal colours: `NO_COLOR=1 ./game/year1`.

To check that your copy matches the one in this repo: `cd game && sha256sum -c SHA256SUMS`.

## 3. Claude and the Ghidra MCP (optional)

Tested with GhidraMCP 2.0.0. Get both files from its
[releases page](https://github.com/LaurieWired/GhidraMCP/releases).

1. In Ghidra's project window choose File, Install Extensions, press +, and pick the GhidraMCP zip. Restart Ghidra.
   The 2.0.0 zip is made for Ghidra 12.1.4. We used it with 12.2 by unzipping it, changing the version line in
   `extension.properties` to 12.2, and putting the folder in Ghidra's `Ghidra/Extensions`. Install it in one place
   only: two copies stop Ghidra from starting.
2. Open year1. In that window choose File, Configure, Developer, and turn on GhidraMCPPlugin. It listens only on your own
   computer, at 127.0.0.1:8080.
3. Install the server: `pipx install ./ghidra_mcp-2.0.0-py3-none-any.whl`
4. Run `claude` in this folder and approve the project's `ghidra` server. Type `/mcp` to see that it is connected.

Claude can then read and rename things in whatever program is open in Ghidra, so keep only the game open.
What it reads is sent to Claude as part of the chat.
