use std::fmt;
use crate::utils;
use crate::math;

pub struct Renderer {
    pub width: u32,
    pub height: u32,
    pub background_color: utils::Color,
    pub stroke_color: utils::Color,
    pub fill_color: utils::Color,           
    pub frame_count: i64,
    pub(crate) scheduler: crate::scheduler::Scheduler,
}

impl fmt::Debug for Renderer {
    fn fmt(&self, f: &mut fmt::Formatter) -> fmt::Result {
        write!(f, "Renderer ({}x{})\nBackground Color: {:?}\nStroke Color: {:?}\nFill Color: {:?}", 
        self.width, self.height, 
        self.background_color, 
        self.stroke_color, 
        self.fill_color)
    }
}

impl Default for Renderer {
    fn default() -> Self {
        Renderer {
            width: 800,
            height: 600,
            background_color: utils::Color::new(0, 255, 255),
            stroke_color: utils::Color::new(255, 255, 255),
            fill_color: utils::Color::new(255, 255, 255),
            frame_count: 0,
            scheduler: crate::scheduler::Scheduler::new(),
        }
    }
}

impl Renderer {
    pub fn new(width: u32, height: u32) -> Self {
        Renderer {
            width,
            height,
            ..Default::default()
        }
    }

    pub fn background(&mut self, color: utils::Color) -> &mut Self {
        self.background_color = color;
        self
    }

    pub fn stroke(&mut self, color: utils::Color) -> &mut Self {
        self.stroke_color = color;
        self
    }

    pub fn fill(&mut self, color: utils::Color) -> &mut Self {
        self.fill_color = color;
        self
    }

    // Getters for shape functions to access renderer state
    pub fn fill_color(&self) -> utils::Color {
        self.fill_color
    }

    pub fn stroke_color(&self) -> utils::Color {
        self.stroke_color
    }

    fn schedule_shape(&mut self, shape_data: crate::shapes::ShapeData) {
        self.scheduler.schedule_shape(shape_data);
    }

    // Shape drawing methods - delegate to shapes module
    pub fn triangle(&mut self, pos: math::Vec2, size: f32) {
        let shape_data = crate::shapes::triangle(self, pos, size);
        self.schedule_shape(shape_data);
    }

    pub fn rectangle(&mut self, pos: math::Vec2, dim: math::Vec2) {
        let shape_data = crate::shapes::rectangle(self, pos, dim);
        self.schedule_shape(shape_data);
    }

    /// Starts the rendering loop by delegating to the windowing module
    pub fn start<F>(self, draw_fn: F)
    where
        F: FnMut(&mut Renderer) + 'static,
    {
        // Delegate to windowing module - this is the clean separation!
        crate::windowing::run(self, draw_fn);
    }
}

