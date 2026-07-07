#!/usr/bin/env python3
"""Generate synthetic memory reference traces for PageWhisper."""

import random
import os

TRACES_DIR = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "traces")
os.makedirs(TRACES_DIR, exist_ok=True)


def gen_loop(path, num_refs=500):
    """Loop pattern: repeating small working set {0..6}"""
    with open(path, 'w') as f:
        for i in range(num_refs):
            page = i % 7
            f.write(f"{page} R\n")


def gen_scan(path, num_refs=500):
    """Scan pattern: monotonically increasing page numbers"""
    with open(path, 'w') as f:
        for i in range(num_refs):
            f.write(f"{i} R\n")


def gen_random(path, num_refs=500, max_page=100):
    """Random pattern: uniformly random page numbers in range"""
    with open(path, 'w') as f:
        for _ in range(num_refs):
            page = random.randint(0, max_page - 1)
            f.write(f"{page} R\n")


def gen_mixed(path):
    """Mixed pattern: loop(200) -> scan(200) -> random(200)"""
    with open(path, 'w') as f:
        for _ in range(200):
            f.write(f"{_ % 7} R\n")
        for i in range(200):
            f.write(f"{i + 100} R\n")
        for _ in range(200):
            f.write(f"{random.randint(0, 99)} R\n")


if __name__ == "__main__":
    random.seed(42)
    gen_loop(os.path.join(TRACES_DIR, "sample_loop.txt"))
    gen_scan(os.path.join(TRACES_DIR, "sample_scan.txt"))
    gen_random(os.path.join(TRACES_DIR, "sample_random.txt"))
    gen_mixed(os.path.join(TRACES_DIR, "mixed_pattern.txt"))
    print("Traces generated in", TRACES_DIR)
