// MIT License

// Copyright (c) 2026 ケイト

// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:

// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.

// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.


#include <iostream>

#include <framegraph/framegraph.hh>

int main(int, char**) {
    fg::FrameGraph frameGraph{};

    // Create passes
    struct TriangleData {
        rhi::FGTextureID mColorTarget{};
        rhi::FGTextureID mDepthTarget{};
        rhi::FGPipelineID mPipeline{};
    };

    auto &data{ frameGraph.GetOrCreate<TriangleData>() };
    frameGraph.AddTask( FGTask::Raster( "SimpleTriangle" )
        .ColorAttachment( data.mColorTarget )
        .DepthAttachment( data.mDepthTarget )
        .Executes( []( RasterContext& ctx, core::Blackboard &b ) -> void {
            const auto &data{ b.Get<TriangleData>() };
            const auto graphicsState{ RenderPassBeginDescription{}
                .SetRenderArea( rhi::Rect{ 1920, 1080 } )
                .AddDepthTarget( data.mDepthTarget )
                .AddRenderTarget( data.mColorTarget, rhi::kColorGreen, rhi::LoadOp::eClear ) };
            ctx.BeginRender( graphicsState );

            ctx.SetViewport( rhi::ViewportState{} )
                .AddViewportAndScissorRect( rhi::Viewport( 1920, 1080 ) ) );

            ctx.Bind( data.mPipeline );
            ctx.Draw( 3 );

            ctx.EndRender();
        } ) );
    
    // Build graph
    frameGraph.Compile();

    // Execute graph
    frameGraph.Execute();

    return 0;
}