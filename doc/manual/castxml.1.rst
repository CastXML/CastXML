.. castxml-manual-description: C-family Abstract Syntax Tree XML Output

castxml(1)
**********

Synopsis
========

::

  castxml ( <castxml-opt> | <clang-opt> | <src> )...

Description
===========

Parse C-family source files and optionally write a subset of the
Abstract Syntax Tree (AST) to a representation in XML.

Source files are parsed as complete translation units using an
internal `Clang`_ compiler.  XML output is enabled by the
``--castxml-output=<v>`` or ``--castxml-gccxml`` option.

.. _`Clang`: https://clang.llvm.org/
.. _`gccxml`: http://gccxml.org

Options
=======

The following command-line options are interpreted by ``castxml``.
Remaining options are given to the internal Clang compiler.

``--castxml-cc-<id> <cc>``, ``--castxml-cc-<id> "(" <cc> <cc-opt>... ")"``
  Configure the internal Clang preprocessor and target platform to
  match that of the given compiler command.  The ``<id>`` names
  a reference compiler with which the given command is compatible.
  It must be one of:

  * ``gnu``: GNU Compiler Collection C++ (g++)
  * ``gnu-c``: GNU Compiler Collection C (gcc)
  * ``msvc``: Microsoft Visual C++ (cl)
  * ``msvc-c``: Microsoft Visual C (cl)

  ``<cc>`` names a compiler (e.g. ``/usr/bin/gcc`` or ``cl``) and
  ``<cc-opt>...`` specifies options that may affect its target
  (e.g. ``-m32``).
  The target platform detected from the given compiler may be
  overridden by a separate Clang ``-target`` option.
  The language standard level detected from the given compiler
  may be overridden by a separate Clang ``-std=`` option.

``--castxml-output=<v>``
  Write XML output to to ``<src>.xml`` or file named by ``-o``.
  The ``<v>`` specifies the "epic" format version number to generate,
  and must be ``1``.

``--castxml-gccxml``
  Deprecated.  Support for `gccxml`_ output will be removed in CastXML 1.0.
  Use ``--castxml-output=`` instead.

  Generate XML output in a format close to that of `gccxml`_.
  Write output to ``<src>.xml`` or file named by ``-o``.
  The gccxml format does not support Clang language modes other than
  ``-std=c++98`` or ``-std=c89``.  This output format may be used with
  language modes ``-std=c++11``, ``-std=c++14``, ``-std=c99``, and
  ``-std=c11`` but the output will not contain implicit move constructors
  or move assignment operators, and may contain ``<Unimplemented/>``
  elements on non-c++98 constructs.

``--castxml-templates=1``
  With ``--castxml-output=1``, include primary class, function, alias and
  variable templates and concept declarations. Parameters appear in order
  with their kinds, declarations and optional defaults. A non-dependent type
  default can also refer to its type node through ``default_type``. Function
  signatures, alias targets and variable types have printed and canonical
  type spellings. Constraints carry printed expressions. A constrained type
  parameter can reference its concept, and a constraint expression can
  reference concepts used in it. These references participate in traversal
  with ``--castxml-start``.

  With Clang 7 and later, user-declared C++17 deduction guides are emitted
  as ``DeductionGuide`` elements. A guide links to its primary template and
  reports its printed and canonical signature, including the deduced
  specialization. Selecting the primary template also selects its
  user-declared guides. With Clang 10 and later, guides retain a written
  ``explicit(...)`` condition and C++20 constraints where present.

  Instantiated records and functions reference their primary template and
  record their specialization kind. With Clang 8 and later, their
  ``canonical_name`` includes the full scope, including inline namespaces.
  The optional ``written_name`` contains the unqualified name and explicit
  template arguments when Clang retains their source range. Instantiation
  kind describes the declaration in the translation unit. Symbol export
  requires separate information from the built library.

``--castxml-interface=1``
  With ``--castxml-output=1``, add ABI and C++ interface metadata:

  * Function and variable declarations report language linkage where
    applicable. Declarations with external formal linkage report visibility,
    explicit assembly labels, weak attributes, and their expected symbol
    names. Clang 19 and later include target object-file decoration and
    report constructor and destructor name variants. These names describe
    declarations. Actual symbol emission and export depend on the build.
  * Function prototypes report their Clang calling convention. Macro wrappers
    around type attributes are unwrapped on Clang 12 and later. Member pointer
    types whose layout Clang can determine report size and alignment in bits.
  * Callable arguments whose resolved type changes under Clang's signature
    adjustment also have an ``adjusted_type`` reference. For example, a
    by-value argument of type ``int *const`` has signature type ``int *``.
  * Complete C++ records report whether they are aggregates. Implicit members,
    defaulted members, destructors, and function template specializations
    report their effective non-throwing status in ``effective_noexcept``
    when Clang has resolved it.
  * With template output enabled, primary class templates report
    ``defined="1"`` when a definition is available in the translation unit,
    or ``defined="0"`` when only declarations are available.
  * With template output enabled, the root carries
    ``template_definitions="1"``. Defined class templates and class template
    partial specializations include a ``Definition`` with declared bases and
    fields, including nested anonymous records. Partial specializations
    also report their template-head constraints when present. Dependent
    definitions describe source declarations and have no instantiated
    sizes or offsets. The ``friend_templates`` list references the class
    templates granted access, and is empty when there are no such grants.
  * On Clang 19 and later, complete dynamic classes include their
    complete-object Itanium vtable groups or Microsoft vftables. Address
    points identify the subobjects and their byte offsets. Slots are indexed
    relative to that table's address point. Negative indices can refer to
    ABI bookkeeping entries. Thunk adjustments are in bytes, except for
    explicitly named table indices. RTTI entries reference a type when RTTI
    is enabled. Construction vtables and standalone Microsoft vbtable
    contents are outside this output.

``--castxml-header-graph=1``
  With ``--castxml-output=1``, mark the document with ``header_graph="1"``
  and include dependencies from the same translation unit.

  * ``FunctionBody`` links to the emitted function or function template and
    gives the definition location and describes its written, non-system
    body, including written constructor
    initializers. A body with no dependencies still has an element.
    ``--castxml-start`` limits which bodies are visited. A referenced
    declaration can be included without collecting its body. Template
    bodies still deferred by delayed template parsing have no body element.
  * ``Call`` distinguishes direct, virtual, constructor, indirect and
    dependent calls. Its target, when present, is a declaration ID.
    An indirect call through a parameter can report the zero-based parameter
    index. A virtual target identifies the declaration selected statically.
  * ``Reference`` links to referenced non-local declarations, and
    ``TypeUse`` links to the types of non-dependent local variables.
    ``CallbackArgument`` records a function passed directly to a
    function-pointer parameter of a free function. ``CallbackBinding``
    links a function to a non-local slot that directly receives its address.
    These facts describe source expressions and do not resolve runtime
    dispatch or follow pointer aliases.
  * ``Include`` links the including and included ``File`` IDs for files
    entered during preprocessing. It reflects this translation unit's
    configuration and excludes directives skipped by an include guard.

``--castxml-source-contracts=1``
  With ``--castxml-output=1``, add source contract metadata.

  * C++20 callable declarations retain dependent ``explicit(...)`` conditions
    and trailing ``requires`` clauses. With template output enabled, primary
    class-template methods also report template-head and trailing constraints
    separately. With Clang 18 or later, explicit C++23 object parameters are
    marked with ``explicit_object="1"``. A lambda closure links to its call
    operator, including the call operator template when template output is enabled.
  * Evaluated ``constexpr`` integer, boolean and enum variables include
    ``initialized_value`` in decimal and its ``initialized_value_kind``.
    Evaluated floating-point constants report ``initialized_float_bits`` as
    fixed-width hexadecimal, most significant digit first, without target
    byte order or padding. ``initialized_float_format`` identifies
    ``ieee-binary16``, ``ieee-binary32``, ``ieee-binary64``,
    ``ieee-binary128`` or ``x87-extended``. These fields preserve signed
    zero. Other formats and unevaluated values omit both fields.
    Evaluated ``constexpr`` arrays of 8-bit plain ``char`` up to 1024 elements
    report ``initialized_bytes`` in element order, including embedded NULs
    and zero fill.
    With template output enabled, variable templates retain their initializer
    and any supported evaluated value. Concrete specializations link to the
    primary template and any selected partial specialization. Argument nodes
    occur in parameter order.
  * With Clang 16 or later, ``ModuleMember`` nodes link named C++20 module
    declarations to their owning module. The ``exported="1"`` attribute marks
    declarations in an export context, including those in export blocks.
    With Clang 19 or later, ``ModuleUnit`` records the named unit and its kind,
    including empty interfaces. ``ModuleImport`` records the resolved target of
    each explicit local named-module, partition or header-unit import and
    marks direct re-exports with ``exported="1"``. Imports are reported
    independently of ``--castxml-start``. Transitive reachability can be computed
    from the direct import edges of the participating units.
  * ``Macro`` nodes describe the active definitions from non-system source
    files after preprocessing, including definitions in macro-only headers.
    Each carries its definition location, ordered parameters and replacement
    tokens. This collection follows the translation unit's preprocessing
    configuration independently of ``--castxml-start``.

``--castxml-start <name>[,<name>]...``
  Start AST traversal at declaration(s) with the given qualified name(s).
  Multiple names may be specified as a comma-separated list or by repeating
  the option.

``-help``, ``--help``
  Print ``castxml`` and internal Clang compiler usage information.

``-o <file>``
  If output is generated (e.g. via ``--castxml-output=<v>``), write
  the output to ``<file>``.  At most one ``<src>`` file may be specified
  as input.

``--version``
  Print ``castxml`` and internal Clang compiler version information.

  Release versions of CastXML use the format::

    <major>.<minor>.<patch>[-rc<n>][-<id>]

  where the ``<patch>`` component is less than ``20000000``, ``<n>``
  is an optional release candidate number, and ``<id>`` may contain
  arbitrary text (in case of development between patch versions).

  Development versions of CastXML use the format::

    <major>.<minor>.<date>[-<id>]

  where the ``<date>`` component is of format ``CCYYMMDD`` and ``<id>``
  may contain arbitrary text.  This represents development as of a
  particular date following the ``<major>.<minor>`` feature release.

Output Format Versions
======================

With ``--castxml-output=<v>``
-----------------------------

The XML root element tag will be of the form:

.. code-block:: xml

  <CastXML format="1.5.0">

* The first component is the ``epic`` format version number given to the
  ``--castxml-output=<v>`` flag, and currently must always be ``1``.
* The second component is the ``major`` format version number and increments
  when a new XML element is added or for other major changes.
  Clients will need updating.
* The third component is the ``minor`` format version number and increments
  whenever a new XML attribute is added to an existing element or a minor
  bug is fixed in the XML output of an existing element or attribute
  (clients should work unchanged unless they want the new info).

With ``--castxml-gccxml``
-------------------------

The XML root element tag will be of the form:

.. code-block:: xml

  <GCC_XML version="0.9.0" cvs_revision="1.139">

The ``version`` number corresponds to the last `gccxml`_ version that was
ever released (for backward compatibility).  The ``cvs_revision`` number is
a running number that is incremented for each minor change in the xml format.


Schema
======

XML Schema that describes both output formats is available:
:download:`castxml.xsd`.

Preprocessing
=============

CastXML preprocesses source files using an internal Clang compiler
using its own predefined macros for the target platform by default.
The ``--castxml-cc-<id>`` option switches the predefined macros
to match those detected from the given compiler command.  In either
case, CastXML always adds the following predefined macros:

``__castxml_major__``
  Defined to the CastXML major version number in decimal.

``__castxml_minor__``
  Defined to the CastXML minor version number in decimal.

``__castxml_patch__``
  Defined to the CastXML patch version number in decimal.

``__castxml_check(major,minor,patch)``
  Defined to a constant expression encoding the three version components for
  comparison with ``__castxml__``.  The actual encoding is unspecified.

``__castxml__``
  Defined to a constant expression encoding the CastXML version components::

    __castxml_check(__castxml_major__,__castxml_minor__,__castxml_patch__)

``__castxml_clang_major__``
  Defined to the value of  ``__clang_major__`` from the internal Clang.

``__castxml_clang_minor__``
  Defined to the value of  ``__clang_minor__`` from the internal Clang.

``__castxml_clang_patchlevel__``
  Defined to the value of  ``__clang_patchlevel__`` from the internal Clang.

Source files may use these to identify the tool that is actually doing the
preprocessing even when ``--castxml-cc-<id>`` changes the predefined macros.

FAQ
===

Why are C++ function bodies not dumped in XML?
----------------------------------------------

This feature has not been implemented because the driving project for which
CastXML was written had no need for function bodies.


Why don't I see templates in the output?
----------------------------------------

By default CastXML emits template instantiations. For example:

.. code-block:: c++

  template <class T> struct foo {};
  typedef foo<int>::foo foo_int;

This instantiates ``foo<int>``, which appears in the output. To also include
the primary template and its parameters, use ``--castxml-output=1`` with
``--castxml-templates=1``. In this mode each emitted class or function
template specialization references its primary template.
