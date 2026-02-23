[![Open in GitHub Codespaces](https://github.com/codespaces/badge.svg)](https://codespaces.new/jdtournier/cpp_assessment2/tree/main?quickstart=1)


# BEng Biomedical Engineering
### Object-Oriented Programming (5CCYB041) &ndash; Assessment 2


## Objective

To demonstrate proficiency in C++ by developing a program to perform a defined computational task.


# Assessment Criteria

Your submission will be marked according to the following criteria:

**40%: Performance**
- Does the program produce output?
- Is the output correct?
- Does the program meet all requirements?

**30%: Design**
- Is the code logically organised?
- Does it make good use of control and data structures?
- Does it make good use of functions?
- Does it make good use of classes?
- Does the code include error checking and appropriate handling?
- Does it make good use of more advanced C++ features such as template programming or operator overloading, where appropriate?

**30%: Maintainability**
- Is the code easily understandable?
- Is the code modular and re-usable?
- Is the code organised across multiple files?
- Are classes, functions and variables given interpretable names?
- Does the code follow established naming conventions?
- Does the code include comments where appropriate?
- Is code indentation correct throughout?




---

# Introduction

In structural bioinformatics, a molecule is represented as a set of atoms, each described by an element name (e.g. H, C, N, O, S, P), its atomic weight in atomic mass units (a.m.u.), and a three-dimensional position (x, y, z) in Angstroms (Å).
From these atomic coordinates and masses, engineers and biophysicists compute geometric descriptors that characterise the molecule's shape and compactness:

- Centre of mass: the mass-weighted average of all atomic positions.
- Radius of gyration: a compactness measure that describes how mass is distributed around the centre of mass.
- Bounding box: the smallest axis-aligned box that contains every atom.
- Pairwise distances: the set of Euclidean distances between every pair of atoms.
- Contact counts: the number of atom pairs that are closer than a chosen cutoff, often used to detect close-range interactions such as hydrogen bonds or van der Waals contacts.

# Instructions

Your task in this assignment is to write a C++ program to read a database of atomic weights and the 3D atomic coordinates of a given molecule from two separate text files, compute a set of structural metrics, and write a formatted analysis report to an output file.

Your program must perform the following main steps:
1. Load a database of standard atomic weights from a text file specified as a command-line argument.
2. Load the atomic coordinates of a molecule from a second text file, looking up each atom's mass in the weights database.
3. Compute the centre of mass and the radius of gyration.
4. Compute the axis-aligned bounding box of the molecule.
5. Compute the set of pairwise distances and their mean and variance.
6. Count the number of atom pairs whose distance is below a cutoff.
7. Write a formatted report to an output text file specified as a command-line argument.

# Program Requirements

## Command-line Interface 

Your program must accept at least three arguments: the filename containing the atomic-weights database, the filename containing the molecule's atomic coordinates, and the filename to use for the output report. 

An optional fourth argument specifies the contact cutoff in Angstroms (if the fourth argument is not specified, the default must be set to 5.0Å).


## Loading the Input Data 

### Atom Database

You are provided with a single file containing the atom database (for the first 5 rows of the periodic table), including the standard atomic weights of the elements used in the exam. The data in this file is formatted as illustrated below:
```
# Atomic weights database
# Column 1: atomic number
# Column 2: element
# Column 3: symbol
# Column 4: atomic weight
1          Hydrogen        H        1.008               
2          Helium          He       4.0026              
3          Lithium         Li       6.94                
4          Beryllium       Be       9.0122              
5          Boron           B        10.81               
…
```

In more detail:
- Blank lines and lines starting with '#' are comments and must be ignored.
- Otherwise, each line contains information about a specific atom: its atomic number (an integer), the name of the element (a string), the symbol for the element (also a string) and its atomic weight (a non-integer number), separated by whitespace.
- Your program must not hard-code atomic masses. It must read them from this database file and look them up by symbol whenever a mass is needed.

###  Molecule Description File

You are provided with one or more molecule description files, each describing the atomic arrangement for a single molecule. The data in each file is formatted as illustrated below:
```
# Synthetic molecule
# Columns: element symbol, x, y, z (Å)
C  0.000  0.000  0.000
C  1.540  0.000  0.000
C  2.310  1.333  0.000
N  3.850  1.333  0.000
O  4.620  2.666  0.000
H  0.500  0.800  0.500
H  0.500 -0.800 -0.500
S  2.800  1.000  2.500
```

In more detail:
- Each non-blank line describes a single atom in the form: SYMBOL x y z, where SYMBOL is an element symbol that must be present in the atom database, and x, y, z are the atom's 3D coordinates in Angstroms (Å).
- Blank lines and lines starting with '#' are comments and must be ignored.
- Your program must be capable of loading any file in this format, regardless of the number of atoms.



## Structural Metrics

Compute the following quantities. Throughout this section:
- *N* is the number of atoms; 
- All sums $\sum_i$ run over $i = 1, …, N$; 
- Atom $i$ has mass $m_i$ and position $r_i = (x_i, y_i, z_i)$; 
- $M = \sum_i m_i$ denotes the total mass of the molecule.

### Centre of Mass

The Centre of Mass is defined as $c = (\bar{x},\bar{y},\bar{z})$, where:

$$ \begin{eqnarray} 
\bar{x} & = & \frac{1}{M} \sum_i m_i x_i \\
\bar{y} & = & \frac{1}{M} \sum_i m_i y_i \\
\bar{z} & = & \frac{1}{M} \sum_i m_i z_i 
\end{eqnarray} $$


### Radius of Gyration $R_g$

A scalar measure of how compactly the mass is distributed around the centre of mass; it has the same units as the coordinates (Å):

$$ R_g = \sqrt{\frac{1}{M} \sum_i m_i \left| r_i - c \right|^2} $$


where:

$$ \left| r_i - c \right|^2 = (x_i-\bar{x})^2 + (y_i-\bar{y})^2 + (z_i-\bar{z})^2 $$
 
### Axis-aligned Bounding Box

The axis-aligned bounding box is the smallest rectangular box that contains every atom and whose edges are parallel with the axes of the coordinate system.  It is defined by two opposite 3D corner points:

$$ \begin{eqnarray}
p_\mbox{min} & = & (x_\mbox{min}, y_\mbox{min}, z_\mbox{min}) & \qquad \mbox{(low corner)} \\
p_\mbox{max} & = & (x_\mbox{max}, y_\mbox{max}, z_\mbox{max}) & \qquad \mbox{(high corner)}
\end{eqnarray} $$

Each of these six scalar coordinates is obtained by taking the minimum or the maximum of the corresponding component over all atoms:

$$ \begin{eqnarray}
x_\mbox{min} & = & \min{ \lbrace x_i \rbrace } & \qquad x_\mbox{max} & = & \max{ \lbrace x_i \rbrace } \\
y_\mbox{min} & = & \min{ \lbrace y_i \rbrace } & \qquad y_\mbox{max} & = & \max{ \lbrace y_i \rbrace } \\
z_\mbox{min} & = & \min{ \lbrace z_i \rbrace } & \qquad z_\mbox{max} & = & \max{ \lbrace z_i \rbrace }
\end{eqnarray} $$

The size of the box along each axis is then the width of the interval on that axis:

$$ \begin{eqnarray}
L_x & = & x_\mbox{max} − x_\mbox{min} \\
L_y & = & y_\mbox{max} − y_\mbox{min} \\
L_z & = & z_\mbox{max} − z_\mbox{min}
\end{eqnarray} $$

### Pairwise Distances

For every pair $(i,j)$ with $i\lt j$, the distance between atoms $i$ and $j$ is:

$$ d_{ij} = \left|r_j − r_i \right| = \sqrt{ (x_j−x_i)^2 + (y_j−y_i)^2 + (z_j−z_i)^2 } $$

For a molecule containing $N$ atoms, there are $K = N(N−1)/2$ such distances.

The mean $\bar{d}$ and variance $\sigma^2_d$ of the pairwise distances are then defined as:

$$ \begin{eqnarray}
\bar{d} & = & \frac{1}{K} \sum_{i\lt j} d_{ij} \\
\sigma^2_d & = & \frac{1}{K} \sum_{i\lt j} (d_{ij}−\bar{d} )^2
\end{eqnarray} $$

### Contact Count

The contact count is the number of atom pairs where the distance is less than or equal to the cutoff value $r_\mbox{cutoff}$ specified on the command line (or left to its default value of 5Å):

$$ n_\mbox{contacts} = \left| \lbrace (i,j) : i < j  \quad \mbox{and} \quad d_{ij} \leq r_{cutoff} \rbrace \right| $$ 


## Writing the Report to File

Your program must write its final report to the text file specified as the third command-line argument. This must include:
- The molecule filename and the weights filename (with the number of elements in the database).
- The number of atoms.
- The centre of mass and the radius of gyration.
- The bounding box (min corner, max corner) and its size along each axis.
- The pairwise-distance metrics: mean and variance, and the contact count for the supplied cutoff.

An example report for the molecule shown in the example above (with a 3.0Å cutoff) is:
```
Biomolecular Structure Analysis Report
--------------------------------------
Molecule file:      molecule1.txt
Atom database:      atom_database.txt  (54 elements)
Number of atoms:    8

Centre of mass:     2.64556 1.0927 0.800579
Radius of gyration: 2.00709

Bounding box (min): 0 -0.8 -0.5
Bounding box (max): 4.62 2.666 2.5
Box size:           4.62 3.466 3

Pairwise distance statistics:
  mean     = 2.8417
  variance = 1.53363
  Contacts (pairs within 3 A): 17
``` 
  
