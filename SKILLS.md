# Omnicron Core Workspace: Execute-Only Cognitive Skills Matrix

```text
CONFIGURATION: FOUR-SOURCE META-COMPILER HARNESS
SOURCE ROOT: /home/main/omi/omnicron
ARTIFACT TARGET: /home/main/omi/omnicron-epistemic-model
TARGET HIDDEN REGISTRY: ../omnicron-epistemic-model/.omi/
```

## [SKILL_01: RUN_OMNICRON_META_COMPILATION]

```text
OBJECTIVE:
  Ingest the four source segments and emit the flat downstream .omi/ asset
  blocks for Layer 3.

SOURCES:
  ../omnicron-port
  ../omnicron-lisp
  ../omnicron-isa
  ../omnicron-canon

TARGET:
  ../omnicron-epistemic-model/.omi/

INVARIANTS:
  Target Directory == flat .omi/ registry
  Target Count     == exactly 21 generated flat files
  Control Envelope == FF 00 1C 1D 1E 1F 20 FF
  Authority Flags  == accepted=0, validated=0, receipted=0

FORBIDDEN:
  writing source code directly inside ../omnicron-epistemic-model
  nested folder layouts inside ../omnicron-epistemic-model/.omi/
  semantic JMP logic inside core route derivation
  socket creation or network activation
  claiming route candidates are validated or receipted

MANDATORY:
  run from /home/main/omi/omnicron
  compile via make meta-compile
  preserve flat hidden target files
  preserve non-authoritative flags at zero

COMPUTE:
  left_torque  = ROL64(active_axis_state, 1)
  right_torque = ROR64(active_axis_state, 2)
  blended      = left_torque ^ right_torque

  OUTPUT_META_COMPUTATION = blended ^ 0x1D1D1D1D1D1D1D1DULL
```

## [SKILL_02: VERIFY_LAYER3_ARTIFACTS]

```text
OBJECTIVE:
  Verify the generated Layer 3 artifact target without manually editing it.

CHECKS:
  target exists: ../omnicron-epistemic-model/.omi/
  flat file count: 21
  no subdirectories below .omi/
  authority flags remain accepted=0, validated=0, receipted=0
  control envelope appears as FF 00 1C 1D 1E 1F 20 FF

COMMANDS:
  make meta-compile
  make meta-verify
```
