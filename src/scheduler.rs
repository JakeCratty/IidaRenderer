use crate::utils;
use crate::math;
use crate::shapes;

pub struct Scheduler{
    pub draw_queue: DrawQueue,
}

pub struct DrawQueue {
    instances: Vec<InstanceItem>
}

impl DrawQueue {
    pub fn new() -> DrawQueue{
        DrawQueue{
            instances: Vec::new(),
        }
    }

    pub fn add_instance_item(&mut self, item: InstanceItem){
        self.instances.push(item);
    }

    pub fn get_items(&self) -> &Vec<InstanceItem>{
        &self.instances
    }

    pub fn get_last_item(&mut self) -> Option<&mut InstanceItem> {
        self.instances.last_mut()
    }

    pub fn is_empty(&self) -> bool {
        self.instances.is_empty()
    }

    pub fn clear(&mut self) {
        self.instances.clear();
    }
}

pub struct DrawCommand {
    pub pos_and_rot: math::Vec4, //4 floats, 16 bytes
    pub scale_and_type: math::Vec4, //2 floats + 1 float for render type + 1 float padding, 16 bytes
    pub fill_color: utils::Color, //4 u8, 4 bytes
    pub stroke_color: utils::Color, //4 u8, 4 bytes
}

pub struct InstanceItem{
    pub shape_type: shapes::ShapeType,
    pub vertices: Vec<f32>,
    pub indices: Vec<u32>,
    pub cmds: Vec<DrawCommand>,
}

impl Scheduler{
    pub fn new() -> Scheduler{
        Scheduler{
            draw_queue: DrawQueue::new(),
        }
    }

    pub fn schedule_shape(&mut self, shape: shapes::ShapeData){
        let cmd = DrawCommand{
            pos_and_rot: math::Vec4::new(shape.position.x, shape.position.y, shape.rotation, 0.0),
            scale_and_type: math::Vec4::new(shape.scale.x, shape.scale.y, shape.render_type as f32, 0.0),
            fill_color: shape.fill_color,
            stroke_color: shape.stroke_color,
        };

        let current_type : shapes::ShapeType = self.draw_queue.get_last_item()
            .map_or(shapes::ShapeType::NONE, |item| item.shape_type.clone());
        if shape.shape_type == current_type {
            self.draw_queue.get_last_item().unwrap().cmds.push(cmd);
        } else {
            let mut new_item = InstanceItem{
                shape_type: shape.shape_type,
                vertices: shape.vertices,
                indices: shape.indices,
                cmds: Vec::new(),
            };
            new_item.cmds.push(cmd);
            self.draw_queue.add_instance_item(new_item);
        }
    }
}