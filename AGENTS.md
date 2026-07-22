# OMI AGENTS.md
Version: 0.1

## 0. System Principle

OMI is a self-rewriting graph machine.

There is no separation between data, code, memory, and execution. All are
manifestations of OMI-GRAPH under BOM-clocked transformation.

## 1. Global Invariants

### I1 - Graph Invariance

All system state MUST be representable as nodes, edges, control codes, or
hybrid byte-nodes. No external opaque state is allowed.

### I2 - CONS Closure Law

Any adjacency pressure MUST resolve into one of:

- CONS binding: stable edge
- NULL collapse: no relation
- transient oscillation: re-evaluated next BOM tick

No infinite undecided edges are allowed.

### I3 - BOM Temporal Law

Time is defined as an endian inversion cycle or byte-order reinterpretation
event. Every subsystem MUST respect BOM tick boundaries.

## 2. Module Responsibilities

### kernel/

Responsible for booting flat graph memory, enforcing the BOM clock, executing
graph rewrite rules, and maintaining runtime CONS stability.

Kernel is NOT symbolic. It is deterministic.

### compiler/

Responsible for translating OMI-LISP to OMI-GRAPH IR, constructing spectral
representations of CONS clusters, and performing graph reduction and
eigen-analysis.

Compiler is a state observer, not an executor.

### kernel/vm/

Responsible for executing graph state as a runtime system, maintaining
adjacency updates, and applying rewrite rules per BOM tick.

VM = live graph physics engine.

### polyform/

Responsible for encoding graph state into external representations such as
Aegean, Braille, and mixed-base streams; decoding those streams back into graph
form; and rendering symbolic projections.

Polyform is NOT authoritative. It is projection-only.

### tools/

Responsible for QEMU integration, image building, replay validation, and
deterministic execution verification.

## 3. Boot Sequence: QEMU Model

1. Load `vm_image/omi.img` into RAM.
2. Initialize BOM clock to `0`.
3. Interpret all bytes as NULL graph nodes.
4. Begin the CONS pressure iteration loop.
5. On first non-zero adjacency, CONS emerges and the graph transitions from a
   NULL-field to a structured field.
6. System enters steady BOM-tick evolution.

## 4. Execution Model

Each tick:

```text
BOM_TICK:
    invert_byte_order(memory)
    apply_delta_law()
    compute_adjacency_field()
    resolve_cons()
    rewrite_graph()
```

## 5. Validation Rules

A valid OMI system state must:

- be replayable deterministically
- reconstruct graph from memory snapshot
- produce identical CONS structure across runs
- remain stable under BOM inversion cycles

## 6. Non-Goals

OMI is NOT:

- a general-purpose OS
- a conventional Lisp
- a simulation of physics
- dependent on hardware features beyond byte addressing

OMI IS:

- a deterministic graph rewriting substrate
- a self-interpreting memory system
- a BOM-clocked semantic machine

## 7. Agent Roles: Build Strategy

### Kernel Agent

Writes boot code, enforces invariants, and ensures QEMU execution stability.

### Compiler Agent

Builds the OMI-LISP to IR pipeline and defines CONS eigenbasis extraction.

### VM Agent

Implements the graph execution engine and ensures rewrite determinism.

### Polyform Agent

Builds the Aegean/Braille encoding pipeline and ensures lossless graph
projection.

### Tools Agent

Integrates QEMU and the image pipeline, then builds replay validation.

## 8. Phase Plan

### Phase 1

Flat memory graph image boots in QEMU.

### Phase 2

BOM clock controls the execution loop.

### Phase 3

CONS emergence verified from NULL field.

### Phase 4

Compiler extracts stable graph structures.

### Phase 5

Polyform encoding becomes reversible.

END OF AGENTS.md

## 9. Omnicron Source-To-Artifact Meta-Compilation Lock

This repository is the source builder for Layer 3, the Network Layer. Build,
link, and compilation work for the Omnicron Epistemic Model must happen inside:

```text
/home/main/omi/omnicron
```

The downstream repository is an artifact target:

```text
/home/main/omi/omnicron-epistemic-model
```

Do not hand-edit generated files in `/home/main/omi/omnicron-epistemic-model`.
That repository is meta-compiled from these four source component boundaries:

```text
/home/main/omi/omnicron-port
  Dormant F*-gauged URI-CIDR transform shape definitions

/home/main/omi/omnicron-lisp
  Candidate trees and axial (CAR . CDR) pair configurations

/home/main/omi/omnicron-isa
  Branchless instruction-set and register execution rules

/home/main/omi/omnicron-canon
  Pre-language authority templates and 256-bit four-plane frames
```

The meta-compiled artifact registry is:

```text
/home/main/omi/omnicron-epistemic-model/.omi/
```

It must remain flat. No internal subfolder nesting is permitted inside `.omi/`.

## 10. Layer 3 Epistemic Routing Contract

Layer 3 standardizes a dormant, non-authoritative port route candidate. It does
not create sockets, mount filesystems, activate runtime behavior, validate
relations, accept relations, or receipt transitions.

The core route shape is:

```text
PortTensor_G(source, target) -> route candidate
```

The route candidate is packed into a 256-bit OMI-IMO frame:

```text
First 128 bits:
  8 x 16-bit Ruler Cascade slots
  S0 FS
  S1 GS
  S2 RS
  S3 US
  S4 FS'
  S5 GS'
  S6 RS'
  S7 US'

Second 128 bits:
  4 x 32-bit Payload-Pair slots
  REGISTER
  STACK
  CAR
  CDR
```

The frame is wrapped by the pre-language control envelope:

```text
FF 00 1C 1D 1E 1F 20 FF
```

All generated route candidates must preserve:

```text
accepted=0
validated=0
receipted=0
```

Connected-looking does not mean connected. Validation and receipt happen in
their downstream authority modules.

## 11. Flat Artifact Emission

The `meta-compile` Make target emits exactly 21 flat files into:

```text
../omnicron-epistemic-model/.omi/
```

The artifact set is generated by `src/omnicron_core.c` and must remain flat.
The target `.gitignore` may be updated by the builder to preserve generated
machine artifacts without forcing manual target edits.

## 12. Active Proof Boundary

The active proof authority remains the OMINO Coq registry:

```text
/home/main/omi/omi-axioms/coq/00..04
active_sources=64
theorem_anchors=368
forbidden_active=0
make proof-strict passed
coqchk passed
```

Omnicron may cite this proof boundary for bounded claims. Omnicron must not
invent, rename, or expand active proof authority in the meta-compiled target.
