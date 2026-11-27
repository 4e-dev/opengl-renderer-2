test_linear_algebra file

things i want to refactor
1. the need for explicit instantiation (but it may be necessary)
2. functions that run the tests can be better written imo

testing:
1. vector tests
    * default constructor
    * array constructor
    * component accessor
    * equality
    * inequality
    * addition
    * subtraction
    * scalar multiplication
    * scalar division
    * dot product
    * distance (length)
    * linear interp
    * normalization [add]
    * cross product [add]

2. matrix tests
    * default constructor
    * initializer list constructor
    * equality
    * inequality
    * addition
    * subtraction
    * scalar multiplication
    * scalar division
    * matrix-vector multiplication
    * vector-matrix multiplication
    * component accessor [add]

2.5. matrix-matrix multiplication
    1. rectangular multiplication
    2. identity matrix
    3. zero matrix
    4. negative values
    5. 1x1 matrix [remove]
    6. associativity

things to eventually consider
* transpose
* matrix inverse
* perspective projection
* orthographic projection
* lookat
* translation / rotation / scaling
