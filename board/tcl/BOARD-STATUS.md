# TCL Flip 2 (Gflip6_TF), MT6739

This local branch adds board source and a complete configuration for
the exact owner stock KEE7 LK (SHA256
b4c6fb1bd081627d677eb3ae2bd72d63a88e3f021dea10d87211237177dd1319).
The stock file is not included. The older owner board's native-key
mapping was corrected using LK disassembly and exact stock DTBO:
volume up 17, volume down 0, power 8. Board selects only a single
volume key from normal boot; both/neither keys and any already-selected
non-normal mode preserve stock choice. Board logs diagnostics and
uses upstream common initialization, including the standard version
variable and OEM version command. No warning suppression,
verification-policy change, lock-state spoof, certificate bypass,
raw-memory commands, storage extensions, or secret access enabled.

All 17 generated configuration fields were independently inspected;
one mistaken malloc signature corrected. Additional stock field
identities, including the five required loader fields, corroborated
against the same binary. This exact configured board source completed
separate full ELF-only compilation and linking (ARM EABI5),
using GNU arm-linux-gnueabi GCC 13.3.0 and explicit Cortex-A15
Thumb assembly flags matching upstream C defaults. Both final ELF
links resolved all symbols; 444 mocked key behavior cases passed.
No extracted raw payload or packaged LK image was produced. The
normal upstream Makefile and build.sh are unchanged on this branch.

**Packaging qualification remains failed.** Installed liblk 3.2.0
(75c8f14f16457b6c53d950d18d1ed7d2a665bed6) no-edit in-memory rebuild
truncated the exact 2,097,152-byte stock image to 673,760 bytes,
discarding 4,696 nonzero bytes beyond framed section end. The
original LK and DTB cert2 content hashes match stock. Historical
owner-modified LK had nonmatching LK cert2 content, even though
owner reports it booted. This does not prove an authenticated or
lossless newly packaged image. No certificate modification or claim
of verified signing has been made.

Current upstream loader also discards stock storage-init status,
does not check UINT64_MAX error from partition-size lookup, and
does not verify independently trusted component integrity. A separate
read-only safety prototype passed 29 inert-data cases but is not
integrated on this source branch. Hardware timing, runtime ABI and
bootloader-image formatting remain unverified. The complete source
configuration is supplied for owner-controlled work, not a claim of
flashable output or on-hardware acceptance.

Detailed local evidence:
- research/kernel/kaeru-config-audit/REPORT.md
- research/kernel/kaeru-loader-safety-audit/REPORT.md
- research/kernel/kaeru-full-compile-only/REPORT.md
- research/kernel/kaeru-full-compile-only/PACKAGING-PREFLIGHT.md

The guarded diagnostic branch t408dl-diagnostic-offline remains intact.

Version exposure is left to ordinary upstream common initialization.
Follow-up detached ELF link checked the weak upstream common_early_init
symbol calling fastboot_publish then fastboot_register_commands. Exactly
one 12-byte built-in command table entry remains, oem kaeru-version;
branding is enabled. Optional memory, fetch, environment, storage,
and spoof commands remain absent. Repeated 444 mocked key cases passed.
No firmware image was generated.
