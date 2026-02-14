# Calculator with Reverse Polish Notation

This calculator works using Reverse Polish Notation.

It tokenises the string input, selecting three types of tokens: numbers, operators and brackets.

## Supported operations:

Addition:           a + b
Subtraction:        a - b
Multiplication:     a * b
Division:           a / b
Raising to power:   a ^ b
Brackets:           (a + b) * c
Unary minus:        -a + b

## Operation priority - from highest to lowest

``Raising to power`` - when raising ``a`` to power ``b``, we must prioritise this operation the highest. It is done, reading the expression from right to left (get power value first, get base value second).

``Multiplication and division`` - when multiplying ``a`` by ``b`` OR dividing ``a`` by ``b``, we must prioritise this operation after the operation of raising to power. We read values ``a`` and ``b`` from left to right. After it we read the operator (``*`` or ``/``) and use it to perform a correct operation.

``Addition and subtraction`` - when adding ``a`` and ``b`` or subtracting ``b`` from ``a``, we must prioritise this operation after multiplication or division. Again, we read the expression from left to right, read the operator (``+`` or ``-``) and perform the correct operation.

``Brackets and Unary minus`` - these operations DO NOT have a priority, however they manage the way we count the values of certain expressions.

For unary minus (``-a``), it is important to remember that it can be distinguished from binary minus (``a - b``) by these factors:
- it is placed in the beginning of an expression
        ``-a + b`` OR ``-(a + b)``

- it is placed right after a bracket
        ``(-a + b)``

- it is placed right after another operator
        ``a * -b``
    
## Conversion to RPN (Reverse Polish Notation) — the “Shunting Yard” algorithm

### Used:

- output queue
- operator stack

### Algorithm:

Process tokens from left to right:

1. If the token is a ``number`` - Add it to the output queue.

2. If the token is an operator ``op1`` -
- While there is an operator ``op2`` on the stack and:
- op2 is not ``(``, and
- the precedence of ``op2`` is higher than that of ``op1``, or the precedence is equal and ``op1`` is left-associative,

pop ``op2`` from the stack to the output queue, then push ``op1`` onto the stack.

3. If the token is ``(`` - Push it onto the stack.

4. If the token is ``)`` - Pop operators from the stack to the output queue until ``(`` is encountered. After it, remove ``(`` from the stack.

If ``(`` is not found → parentheses mismatch error.

5. After all tokens are processed
Pop all remaining operators from the stack to the output queue.

If any ``(`` remains → parentheses mismatch error.

### RPN result

Example

Infix (input expression):
3 + 4 * 2 / (1 - 5) ^ 2


RPN:
3 4 2 * 1 5 - 2 ^ / +


### Evaluating an RPN expression

A number stack is used.

#### Algorithm:
Read the RPN expression from left to right:

1. If the token is a ``number`` - Push it onto the stack.

2. If the token is an ``operator`` - Pop two numbers from the stack:

second popped → right

first popped → left

Perform the operation:

left operator right


Checks:
- division by zero

Push the result back onto the stack.

3. After all tokens are processed
There must be exactly one element left on the stack.

That element is the result.

If there are more or fewer elements → expression error.
    
    
    
