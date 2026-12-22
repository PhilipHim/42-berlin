#!/usr/bin/env python3
from ex0.factory import AquaFactory, CreatureFactory, FlameFactory

# the package only exports factories, not the creature classes
__all__ = ["AquaFactory", "CreatureFactory", "FlameFactory"]
