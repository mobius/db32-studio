#include <windows.h>
#include <stdint.h>
#include <stdio.h>
static int failure(int line){FILE *f=fopen("studio/out/gpu.txt","w");if(f){fprintf(f,"line %d",line);fclose(f);}return 0;}
#include <webgpu/webgpu.h>
// The VM stays deterministic. Present the CUI BGRA canvas through a WebGPU surface.
static WGPUInstance instance;
static WGPUAdapter adapter;
static WGPUDevice device;
static WGPUSurface surface;
static WGPUQueue queue;
static WGPUTextureFormat format;

static WGPURenderPipeline pipeline;
static WGPUTexture source;
static WGPUBindGroup group;
static void clear_image(void){
    if(group)wgpuBindGroupRelease(group);
    if(source)wgpuTextureRelease(source);
    group=NULL;source=NULL;
}
static void setup(void){
    WGPUShaderSourceWGSL code=WGPU_SHADER_SOURCE_WGSL_INIT;
    code.code.data=
      "@group(0) @binding(0) var screen: texture_2d<f32>;\n"
      "@vertex fn vs(@builtin(vertex_index) i:u32)->@builtin(position) vec4f {"
      " return vec4f(f32(i&1u)*4.-1., f32(i>>1u)*4.-1., 0., 1.); }\n"
      "@fragment fn fs(@builtin(position) p:vec4f)->@location(0) vec4f {"
      " return textureLoad(screen, vec2i(p.xy), 0); }";
    code.code.length=WGPU_STRLEN;
    WGPUShaderModuleDescriptor md=WGPU_SHADER_MODULE_DESCRIPTOR_INIT;md.nextInChain=&code.chain;
    WGPUShaderModule module=wgpuDeviceCreateShaderModule(device,&md);
    WGPUColorTargetState target=WGPU_COLOR_TARGET_STATE_INIT;target.format=format;
    WGPUFragmentState frag=WGPU_FRAGMENT_STATE_INIT;
    frag.module=module;frag.targetCount=1;frag.targets=&target;
    WGPURenderPipelineDescriptor pd=WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    pd.vertex.module=module;pd.fragment=&frag;
    pipeline=wgpuDeviceCreateRenderPipeline(device,&pd);
    wgpuShaderModuleRelease(module);
}
static void new_image(int w,int h){
    clear_image();
    WGPUTextureDescriptor desc=WGPU_TEXTURE_DESCRIPTOR_INIT;
    desc.size.width=w;desc.size.height=h;desc.size.depthOrArrayLayers=1;
    desc.format=format;desc.usage=WGPUTextureUsage_CopyDst|WGPUTextureUsage_TextureBinding;
    source=wgpuDeviceCreateTexture(device,&desc);
    WGPUBindGroupEntry entry=WGPU_BIND_GROUP_ENTRY_INIT;
    entry.textureView=wgpuTextureCreateView(source,NULL);
    WGPUBindGroupDescriptor bg=WGPU_BIND_GROUP_DESCRIPTOR_INIT;
    bg.layout=wgpuRenderPipelineGetBindGroupLayout(pipeline,0);
    bg.entryCount=1;bg.entries=&entry;
    group=wgpuDeviceCreateBindGroup(device,&bg);
    wgpuBindGroupLayoutRelease(bg.layout);wgpuTextureViewRelease(entry.textureView);
}
static void render(WGPUTexture texture){
    WGPUCommandEncoder enc=wgpuDeviceCreateCommandEncoder(device,NULL);
    WGPURenderPassColorAttachment color=WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    color.view=wgpuTextureCreateView(texture,NULL);
    color.loadOp=WGPULoadOp_Clear;color.storeOp=WGPUStoreOp_Store;
    WGPURenderPassDescriptor desc=WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    desc.colorAttachmentCount=1;desc.colorAttachments=&color;
    WGPURenderPassEncoder pass=wgpuCommandEncoderBeginRenderPass(enc,&desc);
    wgpuRenderPassEncoderSetPipeline(pass,pipeline);
    wgpuRenderPassEncoderSetBindGroup(pass,0,group,0,NULL);
    wgpuRenderPassEncoderDraw(pass,3,1,0,0);
    wgpuRenderPassEncoderEnd(pass);wgpuRenderPassEncoderRelease(pass);
    WGPUCommandBuffer cmd=wgpuCommandEncoderFinish(enc,NULL);
    wgpuQueueSubmit(queue,1,&cmd);
    wgpuCommandBufferRelease(cmd);wgpuCommandEncoderRelease(enc);wgpuTextureViewRelease(color.view);
}
static int swidth,sheight;
static void got_adapter(WGPURequestAdapterStatus status,WGPUAdapter value,WGPUStringView msg,void *a,void *b){
    if(status==WGPURequestAdapterStatus_Success)adapter=value;
}
static void got_device(WGPURequestDeviceStatus status,WGPUDevice value,WGPUStringView msg,void *a,void *b){
    if(status==WGPURequestDeviceStatus_Success)device=value;
}
int gpu_open(HWND hwnd){
    instance=wgpuCreateInstance(NULL);
    if(!instance)return failure(__LINE__);
    WGPUSurfaceSourceWindowsHWND win=WGPU_SURFACE_SOURCE_WINDOWS_HWND_INIT;
    win.hinstance=GetModuleHandle(NULL);win.hwnd=hwnd;
    WGPUSurfaceDescriptor sd=WGPU_SURFACE_DESCRIPTOR_INIT;
    sd.nextInChain=&win.chain;
    surface=wgpuInstanceCreateSurface(instance,&sd);
    if(!surface)return failure(__LINE__);
    WGPURequestAdapterOptions opts=WGPU_REQUEST_ADAPTER_OPTIONS_INIT;
    opts.compatibleSurface=surface;
    WGPURequestAdapterCallbackInfo ai=WGPU_REQUEST_ADAPTER_CALLBACK_INFO_INIT;
    ai.mode=WGPUCallbackMode_AllowSpontaneous;ai.callback=got_adapter;
    wgpuInstanceRequestAdapter(instance,&opts,ai);
    if(!adapter)return failure(__LINE__);
    WGPUSurfaceCapabilities caps=WGPU_SURFACE_CAPABILITIES_INIT;
    if(wgpuSurfaceGetCapabilities(surface,adapter,&caps)!=WGPUStatus_Success)return failure(__LINE__);
    for(size_t i=0;i<caps.formatCount;i++){
        if(caps.formats[i]==WGPUTextureFormat_BGRA8Unorm||caps.formats[i]==WGPUTextureFormat_BGRA8UnormSrgb)
            format=caps.formats[i];
    }
    wgpuSurfaceCapabilitiesFreeMembers(caps);
    if(!format)return failure(__LINE__);
    WGPURequestDeviceCallbackInfo di=WGPU_REQUEST_DEVICE_CALLBACK_INFO_INIT;
    di.mode=WGPUCallbackMode_AllowSpontaneous;di.callback=got_device;
    wgpuAdapterRequestDevice(adapter,NULL,di);
    if(!device)return failure(__LINE__);
    queue=wgpuDeviceGetQueue(device);
    setup();return queue&&pipeline;
}
int gpu_blit(void *pixels,int w,int h){
    if(w!=swidth||h!=sheight){
        WGPUSurfaceConfiguration config=WGPU_SURFACE_CONFIGURATION_INIT;
        config.device=device;config.format=format;config.width=w;config.height=h;
        config.usage=WGPUTextureUsage_RenderAttachment;new_image(w,h);
        config.presentMode=WGPUPresentMode_Fifo;
        wgpuSurfaceConfigure(surface,&config);swidth=w;sheight=h;
    }
    WGPUSurfaceTexture frame=WGPU_SURFACE_TEXTURE_INIT;
    wgpuSurfaceGetCurrentTexture(surface,&frame);
    if(!frame.texture){swidth=0;return failure(__LINE__);}
    WGPUTexelCopyTextureInfo dst=WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
    dst.texture=source;
    WGPUTexelCopyBufferLayout layout=WGPU_TEXEL_COPY_BUFFER_LAYOUT_INIT;
    layout.bytesPerRow=w*4;layout.rowsPerImage=h;
    WGPUExtent3D extent={w,h,1};
    wgpuQueueWriteTexture(queue,&dst,pixels,(size_t)w*h*4,&layout,&extent);
    render(frame.texture);
    WGPUStatus ok=wgpuSurfacePresent(surface);
    wgpuTextureRelease(frame.texture);
    return ok==WGPUStatus_Success;
}
void gpu_close(void){
    clear_image();if(pipeline)wgpuRenderPipelineRelease(pipeline);
    if(swidth&&surface)wgpuSurfaceUnconfigure(surface);
    if(queue)wgpuQueueRelease(queue);
    if(device)wgpuDeviceRelease(device);
    if(adapter)wgpuAdapterRelease(adapter);
    if(surface)wgpuSurfaceRelease(surface);
    if(instance)wgpuInstanceRelease(instance);
}
