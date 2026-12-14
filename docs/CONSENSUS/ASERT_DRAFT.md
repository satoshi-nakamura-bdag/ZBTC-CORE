# ASERT Difficulty Adjustment — Draft

**Status:** Draft calculation primitive. No network parameters or activation rules are finalized.

## Formula

For an anchor target, evaluation block, target spacing, and half-life:

`exponent = (time_delta - target_spacing * (height_delta + 1)) / half_life`

`next_target = anchor_target * 2^exponent`

The implementation uses the integer-only `aserti3-2d` cubic fixed-point approximation. It does not use floating point. The caller supplies target spacing and half-life; the function does not embed Bitcoin Cash network parameters.

## Inputs

- Anchor target: 256-bit unsigned big-endian integer.
- Proof-of-work limit: 256-bit unsigned big-endian integer.
- Time delta: signed seconds from the anchor block's parent timestamp to the evaluation block timestamp.
- Height delta: evaluation height minus anchor height.
- Target spacing and half-life: positive network parameters in seconds.

## Arithmetic and bounds

- Fixed-point radix: 2^16.
- Fractional exponent is evaluated with the published cubic approximation.
- Intermediate multiplication uses a 576-bit temporary integer to avoid truncation during target scaling.
- Results below one are clamped to target 1.
- Results above the network proof limit are clamped to the supplied proof limit.
- Invalid parameters and arithmetic-domain overflow are rejected.

## Parameters deliberately not selected

- Mainnet target spacing remains a 1-second engineering target, not an activated rule.
- Half-life must be selected only after simulation at the proposed block interval and realistic propagation/hashrate scenarios.
- Mainnet proof limit, anchor block, timestamp rules, activation height, and testnet/regtest behavior remain open.

Bitcoin Cash's aserti3-2d specification uses a 600-second spacing and 172,800-second half-life. Those values are not inherited by ZBTC. The implementation is parameterized so that ZBTC can evaluate alternatives without silently adopting another network's monetary or consensus parameters.

## Conformance validation completed

- Imported all 12 published Bitcoin Cash Node `aserti3-2d` QA vector runs unchanged under `tests/vectors/asert/`.
- Added a C17 test that compares the compact target produced by the ZBTC primitive against all 14,000 upstream rows, including negative timestamp offsets.
- The test passed in the normal CI suite and in the AddressSanitizer/UndefinedBehaviorSanitizer suite (PR #11).
- The upstream 600-second spacing, 172,800-second half-life, and `0x1d00ffff` proof limit are fixture parameters only; they are not ZBTC consensus parameters.

## Remaining validation before consensus use

- Independently review the arithmetic against the published specification and a second implementation.
- Simulate target spacing and half-life combinations under hash-rate shocks, timestamp manipulation, and network propagation delay.
- Test all signed division, shift, saturation, and compact-target boundaries.
- Freeze exact anchor and timestamp semantics before consensus activation.

## Reference

- Bitcoin Cash Node, *2020-NOV-15 ASERT Difficulty Adjustment Algorithm (aserti3-2d)*:
  https://upgradespecs.bitcoincashnode.org/2020-11-15-asert/

This reference is used for the integer approximation structure only; ZBTC parameters and activation semantics remain independent.
