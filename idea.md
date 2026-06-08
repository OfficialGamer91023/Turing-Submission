# Problem Idea and Development

## Initial Concept & Origin Story
The core inspiration for this problem originates from a real-world computational geometry task I tackled during Google Summer of Code (GSoC). My project involved implementing a binary subdivision algorithm to accurately find the intersection points of two Bezier curves. 

During the subdivision process, curves are recursively split, and their segments are enveloped in bounding boxes (or convex hulls). A major hurdle I encountered was formalizing the abstract concepts of these subdivided segments: 
1. How do we define a contiguous "chain" of subdivided bounding boxes representing a single curve?
2. What constitutes a valid intersection between a chain from Curve A and a chain from Curve B?
3. How do we best group and merge these overlapping intervals to find the final intersection regions?

## Refinement into a CP Task
Translating continuous Bezier curve math directly into a competitive programming problem usually results in a messy, precision-heavy nightmare. To adapt my GSoC challenge into an elegant Div1/Div2 task, I stripped away the floating-point curves and abstracted the core logic into discrete, axis-aligned geometry:

1. **Simulating the "Chains" (Rule 1):** Instead of calculating curve continuity, I defined a "chain link" strictly geometrically. Bounding boxes in the same set represent a single subdivided curve if they share exactly one corner (simulating the continuous, non-overlapping sequence of segments from a subdivided Bezier curve).
2. **Simulating the "Intersections" (Rule 2):** Finding where the two different Bezier curves cross becomes finding the strict interior overlaps between the bounding boxes of Set A and Set B. 
3. **Graph Abstraction:** The challenge of grouping intersection intervals organically morphed into finding connected components in a bipartite-like graph.

## Final Formulation Rationale
The resulting problem demands two distinct algorithms merged into a single Disjoint Set Union (DSU) structure, perfectly mimicking the two phases of the curve intersection algorithm:
* **Rule 1 (Building the Chains)** can be efficiently processed in $O(N \log N)$ by grouping the 4 corners of all rectangles and connecting them if they are diagonally opposite and belong to the same set. This simulates reconstructing the curve from unordered bounding boxes.
* **Rule 2 (Finding Crossings)** requires an $O((N+M) \log(N+M))$ Sweep-line approach. By querying active rectangles of Set A against Set B over the Y-axis, we build the cross-set edges representing the actual curve intersections.
* The final answer is the number of unique DSU roots whose component contains at least one vertex from Set A and at least one from Set B, accurately answering: "How many distinct intersection regions exist between these two subdivided curves?"

## References
* **Original Implementation Work:** The geometry concepts abstracted for this problem are directly based on my GSoC work for `lib2geom` (Inkscape). See the merge request here: [lib2geom MR #140: Binary Subdivision Curve Intersections](https://gitlab.com/inkscape/lib2geom/-/merge_requests/140).
