pub mod renderer;
pub mod utils;
pub mod shapes;
pub mod math;
pub mod scheduler;
pub mod windowing;

// Import from the library
fn main() {
    println!("Hello, IidaRenderer!");
    
    let mut renderer = renderer::Renderer::new(1024, 768);
    
    // Method chaining for setup!
    renderer
        .background(utils::Color::new(0, 51, 76))
        .stroke(utils::Color::new(217, 30, 24))
        .fill(utils::Color::new(6, 214, 160));

    renderer.start(draw);
}


fn draw(renderer: &mut renderer::Renderer) {
    renderer.triangle(math::Vec2::new(50.0, 50.0), 100.0);
    renderer.rectangle(math::Vec2::new(200.0, 150.0), math::Vec2::new(300.0, 200.0));
}
