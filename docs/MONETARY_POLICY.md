# ZBTC Monetary Policy — Draft

## Fixed design goals

- Maximum supply: 21,000,000 ZBTC.
- Precision: 8 decimal places.
- Base units: 100,000,000 per ZBTC.
- Developer allocation: 1,100,000 ZBTC, included within the maximum supply.
- Broad issuance-duration target: 60 years.

## Developer allocation

The planned developer allocation is intended to be controlled through a dedicated wallet whose private keys are generated and held by the developer. The allocation must be represented by explicit, consensus-recognized genesis or issuance rules. No private key or invented address may be committed to source control.

## Unresolved consensus decisions

The following are not finalized:

- Initial block subsidy.
- Exact emission curve and subsidy-reduction schedule.
- Whether a terminal/tail emission exists.
- Rounding and dust handling.
- Exact genesis allocation mechanism and spendability rules.
- Fee policy and miner reward composition.
- Formal proof that cumulative issuance never exceeds 21,000,000 ZBTC.

A 60-year target does not by itself define a valid emission schedule. The schedule must be calculated, simulated, and tested in integer base units before it becomes consensus.

## Required tests

- Supply conservation at every transition.
- No over-issuance under boundary conditions.
- Deterministic subsidy calculation across platforms.
- Genesis allocation accounting.
- Developer wallet creation, backup, restore, and spend tests.
- Rounding and final-unit behavior.
