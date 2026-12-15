"""Tests for jointfit.py (weaponmodel's joints, docs/WEAPON_MODELS.md "Joints") on made-up keys; no disc needed.

    python -I test_jointfit.py [-v]
"""
import os, sys, math, unittest
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import jointfit

RS = 16384.0


def quat(axis, deg):
    a = math.radians(deg) / 2; n = math.sqrt(sum(c * c for c in axis))
    return tuple(c / n * math.sin(a) for c in axis) + (math.cos(a),)


def keys_about(j, turns, scale=(1.0, 1.0, 1.0), start=0):
    """a bone's channels turning about point j: [(frame, quaternion)] -> {pos, rot, scale} in file units"""
    bn = dict(pos=[], rot=[], scale=[])
    for k, q in enumerate(turns):
        f = start + k
        RS_ = jointfit._rs_matrix(q, scale)
        T = tuple(j[i] - sum(RS_[i][m] * j[m] for m in range(3)) for i in range(3))
        bn['pos'].append((f, tuple(int(round(v * 65536)) for v in T)))
        bn['rot'].append((f, tuple(int(round(v * RS)) for v in q)))
        bn['scale'].append((f, tuple(int(round(v * 65536)) for v in scale)))
    return bn


def still(n):
    return dict(pos=[(f, (0, 0, 0)) for f in range(n)], rot=[(f, (0, 0, 0, int(RS))) for f in range(n)],
                scale=[(f, (65536,) * 3) for f in range(n)])


class FakeKeys(jointfit.Keys):
    """a skeleton and one timeline without a model file"""
    def __init__(self, parent, bones):
        self.parent, self.rs, self.A, self.loads = parent, RS, dict(bones=bones), {}


class JointFit(unittest.TestCase):
    def test_pivot_found(self):
        j = (2.5, -19.2, 0.3)
        turns = [quat((1, 0.3, 0.2), a) for a in range(-40, 41, 10)] + [quat((0.2, 0, 1), a) for a in (-30, 30)]
        K = FakeKeys([-1], [keys_about(j, turns)])
        J, n = jointfit.solve(K, 0, (3.4, -20.8, 0.3))
        self.assertLess(math.dist(J, j), 0.05)                 # the holds bias a solve a little

    def test_undetermined_direction_from_mirror(self):
        # the left turns every way, the right only about x: its x comes from the left's, mirrored (not its survey's)
        jl, jr = (2.5, -19.2, 0.25), (-2.5, -19.2, 0.25)
        left = keys_about(jl, [quat((1, 0.4, 0.3), a) for a in range(-40, 41, 10)] + [quat((0, 0.3, 1), a) for a in (-30, 30)])
        right = keys_about(jr, [quat((1, 0, 0), a) for a in range(-40, 41, 10)])
        K = FakeKeys([-1, -1], [left, right])
        Jl, Jr = jointfit.solve_pair(K, 0, 1, (3.4, -20.8, 0.3), (-3.3, -20.8, 0.3))
        self.assertLess(math.dist(Jl, jl), 0.05)
        self.assertLess(abs(Jr[0] - jr[0]), 0.2)               # the survey's x was 0.8 further out
        self.assertLess(abs(Jr[1] - jr[1]) + abs(Jr[2] - jr[2]), 0.05)

    def test_conjugate_turns_about_moved_joint(self):
        j, D = (3.0, -19.0, 0.0), (-0.8, 0.0, 0.4)
        bn = keys_about(j, [quat((1, 0, 0.2), a) for a in (0, 30, 60)])
        K = FakeKeys([-1], [bn])
        jointfit.conjugate(K, {0: D})
        moved = tuple(a + b for a, b in zip(j, D))
        for f in range(3):
            W = K.world(K.A['bones'], f, [0])
            self.assertLess(math.dist(jointfit.apply(W[0], moved), moved), 1e-3)   # the moved joint holds still

    def test_pin_under_a_stretched_parent(self):
        # root stretched (1, 1.25, 1.4) and turned; chest (1) and pelvis (2) both on it; the chest pinned at the waist
        root = dict(pos=[(0, (0, 0, 0)), (1, (0, 65536, 0))], rot=[(0, (0, 0, 0, int(RS))), (1, tuple(int(v * RS) for v in quat((0, 1, 0), 40)))],
                    scale=[(0, (65536,) * 3), (1, (65536, 81920, 91750))])
        chest = keys_about((0.0, -16.0, 0.0), [quat((1, 0, 0), 0), quat((0.3, 0, 1), 25)])
        pelvis = keys_about((0.0, -14.0, 0.0), [quat((1, 0, 0), 0), quat((1, 0, 0), -20)])
        K = FakeKeys([-1, 0, 0], [root, chest, pelvis])
        p, q = (0.0, -15.0, 0.1), (0.0, -15.2, 0.1)
        jointfit.pin(K, [('waist', 1, 2, p, q)])
        for f in (0, 1):
            W = K.world(K.A['bones'], f, [1, 2])
            self.assertLess(math.dist(jointfit.apply(W[1], p), jointfit.apply(W[2], q)), 1e-3)

    def test_mirrored_boxes(self):
        self.assertTrue(jointfit.mirrored(((3.01, -12.27, -1.11), (5.31, -9.79, 1.53)), ((-5.21, -11.96, -1.11), (-3.3, -9.79, 1.53))))
        self.assertFalse(jointfit.mirrored(((3.0, -12.0, -1.0), (5.3, -9.8, 1.5)), ((-5.2, -10.0, -1.0), (-3.3, -7.0, 1.5))))


if __name__ == '__main__':
    unittest.main()
