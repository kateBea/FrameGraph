# FrameGraph
Simple API agnostic implementation of a frame rendergraph. 

A framegraph is a direct acyclic graph the used to synchronize resource usage accrosss multiple passes.
The motivation for this pattern comes from the fact that modern graphics APIs like Vulkan and Direct3D 12
offload the control of resource lifetime and synchronization to the application so it is the job of the programmer
and not the driver implementor to ensure resources are properly handled accross different usages.

In this repo I will just implement a simple API agnostic framgraph just to play around with this pattern. This is my own implementation
of it based of what I have explored so far, I will try to document here stuff I found along the way, references will be linked below.

# General Idea

The framegraph consists of passes (group of work we want to execute in the GPU), each pass consumes or resources for reading or writing.
Passes need to previously list/mark the resources they will consume before execution phase. At the point of creation we specify the list of resources it consumes and the execution lambda.

Graph construction can happen once every fram in which case it is considered dynamic, or only upon changes in which case is considered static.
In this case I adopted the rebuild upon change cause of the overhad of graph recosntruction a dynamic framegraph may come up with, specially when you have a frame with too many resources and passes.


# References
Implementing a Graphics API agnostic framgrepah based these resources:
https://ipotrick.github.io/site/blogs/practical-efficient-rendergraphs/

# License

The project is distributed under the [MIT license](LICENSE).