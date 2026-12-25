"""Tests for tools/stack_args.py."""
import unittest

import stack_args

FRONT = """\t.globl\tstack_args_front
\t.ent\tstack_args_front
stack_args_front:
\t.frame\t$sp,160,$31
\tjal\tstack_args_callee
\tj\t$31
\t.end\tstack_args_front
"""
OWN = """\t.globl\tfunc_00400000
\t.ent\tfunc_00400000
func_00400000:
\tlw\t$2,152($sp)
\tj\t$31
\t.end\tfunc_00400000
"""
HEAD = "\t.file\t1 \"x.c\"\n\t.text\n"


class StackArgsTest(unittest.TestCase):
    def test_only_the_front_function_goes(self):
        tail = "\t.extern\tstack_args_callee, 0\n\t.extern\tfunc_00500000, 0\n"
        self.assertEqual(stack_args.drop_front(HEAD + FRONT + OWN + tail), HEAD + OWN + "\t.extern\tfunc_00500000, 0\n")

    def test_missing_front_is_an_error(self):
        with self.assertRaisesRegex(ValueError, "no function"):
            stack_args.drop_front(HEAD + OWN)

    def test_a_file_that_uses_the_front_is_an_error(self):
        with self.assertRaisesRegex(ValueError, "used by the file"):
            stack_args.drop_front(HEAD + FRONT + OWN.replace("j\t$31", "jal\tstack_args_front"))


if __name__ == "__main__":
    unittest.main()
