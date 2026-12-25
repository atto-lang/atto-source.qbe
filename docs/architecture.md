# atto-source.qbe architecture

Status: **scaffold** (2026-12-25). Nothing here is implemented beyond the fail-closed stub.

## Pipeline

```text
Atto MIR -> QBE IL text -> qbe -> assembly -> cc/as -> link with OresVM runtime (C ABI)
```

## What is shared, what is unique

| Layer | Source |
|---|---|
| Grammar and semantics | atto-spec (normative) |
| Portable core/alloc/std `.atto` | atto-common-source |
| Target profiles and capability limits | atto-target-profiles |
| Runtime root, scheduler, actor heaps (C ABI) | OresVM / ores-scheduler, consumed through the common native C ABI |
| Intermediate representation | A versioned Atto MIR interchange; until one is ratified, consume the typed linked IR contract (`atto-spec/language/typed-linked-ir-v1.md`) and record the exact schema version |
| **Unique to this repository** | **QBE** SSA intermediate language (amd64, arm64, rv64), assembled and linked with the system toolchain. |

The long-term goal is that frontends and backends combine through the MIR interchange (for example an OCaml frontend with a GCC backend), so this repository should keep its frontend and backend halves separable.

## Milestones

0. M0 scaffold and fail-closed stub (this PR).
1. M1 scalar MIR subset to QBE IL; golden IL tests; run produced binaries.
2. M2 aggregates and ownership drop points; differential tests against atto-source.llvm and atto-source.cranelift.
3. M3 actor entry/exit and continuations through the C ABI.

## Risks and constraints

- QBE has no vectorizer and few optimizations; it is a latency/footprint backend, not a throughput backend.
- QBE targets are limited; other targets must be rejected, not attempted.

## Evidence rules

Each milestone is complete only with executed positive and negative fixtures recorded in atto-platform-conformance (exact head, toolchain, target, executed steps). Golden-file or host-only tests are useful but are not guest-execution evidence.
