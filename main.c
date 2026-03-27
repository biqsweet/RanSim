#include "RanGL.h"

int main(void) {
    GLFWwindow* window = rangl_init(WIDTH, HEIGHT, "Real Ass Ni");
    if (!window) return -1;
    IOState io;
    io_init(&io, window);


    Camera cam1 = {
        .pos = {19.f, 19.f, 19.f},
        .yaw = deg_to_rad(-45),
        .pitch = deg_to_rad(-45),
        .speed = 10.f,
        .sensitivity = 0.002f,
        .fov = deg_to_rad(60.f),
        .is_freecam = 1,
    };
    Box cam1Cube = make_box_cube(cam1.pos, .1f, WHITE);
    Camera cam2 = {
        .pos = {0.f, 0.f, 0.f},
        .yaw = 0.f,
        .pitch = 0.f,
        .speed = 10.f,
        .sensitivity = 0.002f,
        .fov = deg_to_rad(60.f),
        .orbit_r = 5.f,
        .is_freecam = 0,
    };
    int cam1Active = 1;

    float pole_colors[2][3] = {{RED.x, RED.y, RED.z}, {BLUE.x, BLUE.y, BLUE.z}};
    Sphere ball1 = make_sphere((Vec3){0.f, 0.f, 0.f}, 0.5f, pole_colors);
    Sphere ball2 = make_sphere((Vec3){1.f, 0.f, 0.f}, 0.5f, pole_colors);
    Box cube = make_box_cube((Vec3){2.f, 0.f, 0.f}, 1.f, RED);
    Box cube1 = make_box_cube((Vec3){4.f, 0.f, 3.f}, 1.f, BLUE);
    Icosahedron icosahedron = make_icosahedron((Vec3){-2.f, 0.f, 1.f}, 1.f, ORANGE);
    Vec2 menu_center = {WIDTH * 0.5f, HEIGHT * 0.5f};
    float btn_w = 220.f;
    float btn_h = 50.f;
    float gap = 70.f;
    Rect menu_bg = make_rect(menu_center, 300.f, 400.f, (Vec4){0.1f, 0.1f, 0.1f, 0.8f});
    Rect resume_btn = make_rect((Vec2){menu_center.x, menu_center.y - (gap * 0.5f)}, btn_w, btn_h, GREEN);
    Rect quit_btn = make_rect((Vec2){menu_center.x, menu_center.y + (gap * 0.5f)}, btn_w, btn_h, RED);
    Rect health_bar = make_rect((Vec2){WIDTH * 0.5f, HEIGHT - 40.f}, 500.f, 25.f, RED);
    Vec3 spin_axis = {1.f, 0.5f, -0.2f};

    Box room = make_box_cube(V3_ZERO, 40.f, GRAY);

    rangl_set_light((Vec3){0.f, 19.f, 0}, 0);
    rangl_set_light((Vec3){0.f, -19.f, 0}, 1);
    rangl_set_light(cube1.pos, 2);
    float clear_poles[2][3] = {{1, 1, 1}, {1, 1, 1}};
    Sphere light_bulbs[] = {
        make_sphere(rangl_get_light_pos(0), 0.1f, clear_poles),
        make_sphere(rangl_get_light_pos(1), 0.1f, clear_poles),
        make_sphere(rangl_get_light_pos(2), 0.1f, clear_poles),
    };

    double prev = glfwGetTime();
    while (!glfwWindowShouldClose(window)) {
        rangl_clear(0.1f, 0.1f, 0.15f, 1.f);
        double now = glfwGetTime();
        float dt = (float)(now - prev);
        prev = now;

        io_update(&io, window);
        glfwPollEvents();
        if (io_key_pressed(&io,GLFW_KEY_P)) cam1Active = !cam1Active;

        Vec3 forward = camera_forward(&cam2);
        if (cam1Active) {
            camera_update(&cam1, &io, dt);
            rangl_set_camera(&cam1, WIDTH, HEIGHT);
            translate_box(&cam1Cube, cam1.pos);
        }
        else {
            // freecam
            rangl_set_camera(&cam2, WIDTH, HEIGHT);
            cam2.target = ball1.pos;
            camera_update(&cam2, &io, dt);

            forward.y = 0.f;
            forward = v3norm(forward);
            Vec3 right = v3norm(v3cross(forward, V3_J));
            if (io_key_held(&io, GLFW_KEY_W)) ball1.vel = v3add(ball1.vel, v3scale(forward, -5.f * dt));
            if (io_key_held(&io, GLFW_KEY_S)) ball1.vel = v3add(ball1.vel, v3scale(forward, 5.f * dt));
            if (io_key_held(&io, GLFW_KEY_A)) ball1.vel = v3add(ball1.vel, v3scale(right, 5.f * dt));
            if (io_key_held(&io, GLFW_KEY_D)) ball1.vel = v3add(ball1.vel, v3scale(right, -5.f * dt));
            if (io_key_held(&io, GLFW_KEY_SPACE)) ball1.vel = v3add(ball1.vel, v3scale(V3_J, 50.f * dt));
            draw_box(&cam1Cube);
        }

        if (!io.paused) {
            rotate_box(&cube, spin_axis, 30.f, dt);
            v3rotate_around(&spin_axis, V3_J, -10.f, dt);
            icosahedron_orbit(&icosahedron, cube1.pos, V3_J, -90, dt);
            ball1.vel.y -= 9.8f * dt;
            ball2.vel.y -= 9.8f * dt;

            move_sphere(&ball1, ball1.vel, dt);
            move_sphere(&ball2, ball2.vel, dt);

            resolve_sphere_room(&ball1, &room, 0.6f);
            resolve_sphere_room(&ball2, &room, 0.6f);

            resolve_sphere_sphere(&ball1, &ball2, 0.6f);
            resolve_sphere_box(&ball1, &cube1, 0.6f);
            resolve_sphere_box(&ball1, &cube, 0.6f);

            Vec3 axis = v3cross(V3_J, ball1.vel);

            if (v3len2(axis) > 1e-6f) {
                axis = v3norm(axis);

                float speed = v3len(ball1.vel);
                float angle_deg = rad_to_deg(speed / ball1.r);

                rotate_sphere(&ball1, axis, angle_deg, dt);
            }
            Vec3 axis2 = v3cross(V3_J, ball2.vel);

            if (v3len2(axis2) > 1e-6f) {
                axis2 = v3norm(axis2);

                float speed = v3len(ball2.vel);
                float angle_deg = rad_to_deg(speed / ball1.r);

                rotate_sphere(&ball2, axis2, angle_deg, dt);
            }
        }

        draw_box(&room);
        draw_icosahedron(&icosahedron);
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        draw_box(&cube);
        draw_box(&cube1);
        draw_sphere(&ball1);
        draw_sphere(&ball2);

        for (int i = 0; i < sizeof(light_bulbs) / sizeof(light_bulbs[0]); i++) {
            Vec3 p = rangl_get_light_pos(i);
            translate_sphere(&light_bulbs[i], p);
            draw_sphere(&light_bulbs[i]);
        }

        draw_rect(&health_bar);
        if (io.paused) {
            draw_rect(&menu_bg);
            draw_rect(&resume_btn);
            draw_rect(&quit_btn);
        }
        glfwSwapBuffers(window);
    }

    rangl_cleanup(window);
    return 0;
}
