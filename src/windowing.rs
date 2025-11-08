use crate::renderer::Renderer;
use winit::{
    application::ApplicationHandler,
    event::WindowEvent,
    event_loop::{ActiveEventLoop, ControlFlow, EventLoop},
    window::{Window, WindowId},
};

// Application handler for the new winit API
pub struct RendererApp<F>
where
    F: FnMut(&mut Renderer),
{
    pub renderer: Renderer,
    pub draw_fn: Box<F>,
    pub window: Option<Window>,
}

impl<F> ApplicationHandler for RendererApp<F>
where
    F: FnMut(&mut Renderer),
{
    fn resumed(&mut self, event_loop: &ActiveEventLoop) {
        if self.window.is_none() {
            let window_attrs = Window::default_attributes()
                .with_title("IidaRenderer")
                .with_inner_size(winit::dpi::LogicalSize::new(
                    self.renderer.width,
                    self.renderer.height,
                ));
            
            self.window = Some(event_loop.create_window(window_attrs).unwrap());
            println!("Window created");
        }
    }

    fn window_event(
        &mut self,
        event_loop: &ActiveEventLoop,
        _window_id: WindowId,
        event: WindowEvent,
    ) {
        match event {
            WindowEvent::CloseRequested => {
                println!("Close requested, shutting down...");
                event_loop.exit();
            }
            WindowEvent::RedrawRequested => {
                // Call the user's draw function
                self.renderer.frame_count += 1;
                (self.draw_fn)(&mut self.renderer);
                
                // Render the scheduled shapes
                for shape_item in self.renderer.scheduler.draw_queue.get_items() {
                    println!(
                        "Rendering shape: {:?} with {} vertices and {} indices",
                        shape_item.shape_type,
                        shape_item.vertices.len() / 2,
                        shape_item.indices.len()
                    );
                }
                
                // Clear the draw queue for next frame
                self.renderer.scheduler.draw_queue.clear();
                
                // Exit after one frame (you can change this logic)
                // if self.renderer.frame_count >= 1000 {
                //     event_loop.exit();
                // }
                
                // Request another redraw for continuous rendering
                if let Some(window) = &self.window {
                    window.request_redraw();
                }
            }
            _ => (),
        }
    }
}

/// Entry point to start the window and event loop
/// This is called by Renderer::start()
pub(crate) fn run<F>(renderer: Renderer, draw_fn: F)
where
    F: FnMut(&mut Renderer) + 'static,
{
    println!("Starting renderer with dimensions: {}x{}", renderer.width, renderer.height);
    
    let event_loop = EventLoop::new().unwrap();
    event_loop.set_control_flow(ControlFlow::Poll);
    
    let mut app = RendererApp {
        renderer,
        draw_fn: Box::new(draw_fn),
        window: None,
    };
    
    let _ = event_loop.run_app(&mut app);
}