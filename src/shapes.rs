use crate::math;
use crate::utils;



pub struct ShapeData {
    pub shape_type: ShapeType,
    pub render_type: u8,
    pub vertices: Vec<f32>,
    pub indices: Vec<u32>,
    pub position: math::Vec2,
    pub rotation: f32,
    pub scale: math::Vec2,
    pub fill_color: utils::Color,
    pub stroke_color: utils::Color,
}
#[derive(Clone, PartialEq, Debug)]
pub enum ShapeType {
    RECTANGLE,
    CIRCLE,
    TRIANGLE,
    LINE,
    NONE
}

const TRIANGLE_VERTS: [f32; 6] = [
    -0.5, 0.5,
     0.5, 0.5,
     0.0, -0.5
];

const TRIANGLE_INDICES: [u32; 3] = [
    0, 1, 2
];

const RECTANGLE_VERTS: [f32; 8] = [
	-0.5, -0.5,
	 0.5, -0.5,
	 0.5,  0.5,
	-0.5,  0.5,
];

const RECTANGLE_INDICES: [u32; 6] = [
    0, 1, 2,
    2, 3, 0,
];

// Free functions for drawing shapes - take renderer as parameter
pub fn triangle(renderer: &mut crate::renderer::Renderer, pos: math::Vec2, size: f32) -> ShapeData {
    let fill = renderer.fill_color();
    let stroke = renderer.stroke_color();
    
    println!("Scheduling a triangle at ({}, {}) with size {}", pos.x, pos.y, size);
    
    let shape_data = ShapeData {
        shape_type: ShapeType::TRIANGLE,
        render_type: 0,
        vertices: TRIANGLE_VERTS.iter().cloned().collect(),
        indices: TRIANGLE_INDICES.iter().cloned().collect(),
        position: pos,
        rotation: 0.0,
        scale: math::Vec2::new(1.0, 1.0),
        fill_color: fill,
        stroke_color: stroke,
    };
    
    shape_data
}

pub fn rectangle(renderer: &mut crate::renderer::Renderer, pos: math::Vec2, dim: math::Vec2) -> ShapeData {
    let fill = renderer.fill_color();
    let stroke = renderer.stroke_color();
    
    println!("Scheduling a rectangle at ({}, {}) with width {} and height {}", pos.x, pos.y, dim.x, dim.y);
    
    let shape_data = ShapeData {
        shape_type: ShapeType::RECTANGLE,
        render_type: 0,
        vertices: RECTANGLE_VERTS.iter().cloned().collect(),
        indices: RECTANGLE_INDICES.iter().cloned().collect(),
        position: pos,
        rotation: 0.0,
        scale: math::Vec2::new(1.0, 1.0),
        fill_color: fill,
        stroke_color: stroke,
    };
    
    shape_data
}