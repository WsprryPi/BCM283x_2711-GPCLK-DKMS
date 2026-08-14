#!/usr/bin/env python3
# SPDX-License-Identifier: MIT

"""Reproduce the Phase L1D primary fixed-parent arithmetic."""

import math


SCALE = 4096.0
CENTER_HZ = 14_097_100.0
SPACING_HZ = 12_000.0 / 8192.0


def endpoint(parent_hz: float, requested_hz: float) -> tuple[int, float, float]:
    word = math.floor(parent_hz * SCALE / requested_hz)
    actual = parent_hz * SCALE / word
    adjacent = parent_hz * SCALE / (word + 1)
    return word, actual, actual - adjacent


def require(condition: bool, message: str) -> None:
    if not condition:
        raise SystemExit(message)


require(math.isclose(162 * 8192.0 / 12_000.0, 110.592), "WSPR duration")
expected = {
    500_000_000.0: (145278, 14_097_110.367708806, 97.034742583),
    750_000_000.0: (217917, 14_097_110.367708806, 64.689976815),
    54_000_000.0: (15690, 14_097_131.931166347, 898.421511130),
}
for parent, (expected_word, expected_actual, expected_step) in expected.items():
    results = [
        endpoint(parent, CENTER_HZ + (tone - 1.5) * SPACING_HZ)
        for tone in range(4)
    ]
    require(len({word for word, _, _ in results}) == 1, "WSPR collapse")
    word, actual, step = results[0]
    require(word == expected_word, "selected divider word")
    require(math.isclose(actual, expected_actual, abs_tol=1e-9), "actual rate")
    require(math.isclose(step, expected_step, abs_tol=1e-9), "adjacent step")
    keyed_words = [
        endpoint(parent, frequency)[0]
        for frequency in (14_097_050.0, 14_097_055.0)
    ]
    require(keyed_words[0] == keyed_words[1], "5 Hz keyed collapse")

print("Phase L1D static-divider arithmetic: PASS")
