# Visual Studies (Group L)

Open [index.html](index.html) directly in a modern browser. This offline page
uses no network resources or JavaScript dependencies.

The interactive study includes historical timing distributions, an empirical
CDF and histogram, a row/column traversal model, deadline/drift diagrams,
a controlled event-loop model and process/thread relationships.
The timing plots contain the 1,024 original C++ and Node.js observations each;
the other diagrams are explanatory models rather than measured hardware traces.

Regenerate the page from the preserved source CSV files:

```bash
python3 -B visual-studies/build.py
```

The generator validates the input header and sample count. The template is
[template.html](template.html); generated HTML is tracked for offline use.
