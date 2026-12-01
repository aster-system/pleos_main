//******************
//
// main.cpp
//
//******************
// Presentation :
//
// PLEOS, by Aster System, is a project which aims education.
// By using the power of SCLS and other Aster System's tools, we created  this.
// We want to make education easier for everyone (teachers, as students and pupils).
// The software is made in french, because the main goal is France educational system.
// For more information, see : https://aster-system.github.io/aster-system/projects/pleos.html.
//
// The "Maths" part aims mathematics lessons.
// Its goal is to provide a big amount of well structured informations, with animations and solving system.
//
// This file contains the main part of the prototype software.
//
//******************
//
// License (GPL V3.0) :
//

// Copyright (C) 2024 by Aster System, Inc. <https://aster-system.github.io/aster-system/>
// This file is part of PLEOS.
// PLEOS is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
// PLEOS is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
// You should have received a copy of the GNU General Public License along with PLEOS. If not, see <https://www.gnu.org/licenses/>.
//

#include <chrono>

// Include PLEOS Hub header
#include "../headers/pleos_hub.h"

#define OTL
#ifdef OTL
#include "../../../one_thousand_ludo/ludo.h"
#endif // OTL

// Include PLEOS Test header
#include "../../../scls-image-michelangelo/scls_image_directory/scls_image_table.h"
#include "../../../scls-image-michelangelo/scls_image_directory/scls_image_turtle.h"

// Init SCLS
SCLS_INIT

// Execute a command
int command(int argc, char* argv[]) {
    if(argc <= 1){return PLEOS_COMMAND_NOT_ENOUGH_PARAMETERS;}

    // Parameters
    std::string command_name;
    std::string command_full;
    std::string command_full_direct;
    std::vector<std::string> command_parameters;

    // Command full direct
    for(int i = 0;i<argc - 1;i++){if(i != 0){command_full_direct += std::string(" ");}command_full_direct += argv[1 + i];}

    // Output
    std::string log = std::string("./tests/log.png");
    std::string output = std::string("./tests/solve.png");
    if(!std::filesystem::exists(std::string("./tests/"))){log = std::string("./log.txt");output = std::string("./solve.png");}

    // Log
    double start = scls::time_ns();
    std::string timestamp = scls::current_date().to_std_string();
    scls::append_in_file(log, timestamp + " - Information : éxécution de la commande \"" + command_full_direct + "\"...\n");

    // Log
    #define LOG_FOR_END\
    double time_end = scls::time_ns();\
    timestamp = scls::current_date().to_std_string();\
    scls::append_in_file(log, timestamp + " - Information : fin de la dernière commande (éxécutée en " + scls::format_number_to_text((time_end - start) / 1000000000.0, 5) + " secondes)\n");\

    // Parameters values
	if(std::string(argv[1]) == std::string_view("-f")){
        if(argc >= 3){
            if(!std::filesystem::exists(argv[2])){return PLEOS_COMMAND_UNKNOWN_FILE;}

            std::string file_content = scls::read_file(argv[2]);
            command_parameters = scls::cut_string(file_content, std::string("-p"), false, false);

            command_name = command_parameters.at(0);
            command_name = scls::remove_space(command_name);
            command_name = scls::format_string_break_line(command_name, "");
            command_full = command_name;

            command_parameters.erase(command_parameters.begin());
            for(std::size_t i = 0;i<command_parameters.size();i++){command_full += std::string(" ") + command_parameters.at(i);}
        }
        else{return PLEOS_COMMAND_NOT_ENOUGH_PARAMETERS;}
    }
    else {
        // Parameters
        command_name = argv[1];
        command_full = command_name;
        command_parameters = std::vector<std::string>(argc - 2);
        for(int i = 0;i<argc - 2;i++){
            command_parameters[i] = argv[2 + i];
            command_full += std::string(" ") + argv[2 + i];
        }
    }

	// Execute
	try {
		#ifdef OTL
	    if(command_name == std::string_view("generate_ludo")) {return generate_ludo_game();}
	    else if(command_name == std::string_view("generate_ludo_video")) {return generate_ludo_video();}
	    else if(command_name == std::string_view("trombi") || command_name == std::string_view("trombinoscope")) {
            int error = 0;
            if(command_parameters.size() <= 0){error = PLEOS_COMMAND_NOT_ENOUGH_PARAMETERS;}
            else{error = photo_directory(command_parameters.at(0));}

            // Error handling
            if(error < 0) {
                timestamp = scls::current_date().to_std_string();
                scls::append_in_file(log, timestamp + " - Erreur : la commande \"" + command_full + "\" a généré l'erreur " + std::to_string(error) + "\n");
            }

            LOG_FOR_END
            return error;
	    }
	    else {
		#endif // OTL

            int error = pleos::execute(command_name, output, command_parameters);
            if(error < 0) {
                timestamp = scls::current_date().to_std_string();
                scls::append_in_file(log, timestamp + " - Erreur : la commande \"" + command_full + "\" a généré l'erreur " + std::to_string(error) + "\n");
            }

            LOG_FOR_END
            return error;

		#ifdef OTL
	    }
		#endif // OTL
	}
	catch (std::exception* e) {
	    std::cout << "B " << std::endl;
	    return PLEOS_COMMAND_INTERNAL_ERROR;
	}

	// Undef
	#undef LOG_FOR_END

	return 0;
}

double t = 1.0;
void scalar_field_2d_colored(scls::Image image, scls::Formula_Base* formula, scls::Plane_Base* base) {
    // Datas

    // Browse the image
    for(int y_pixel = 0;y_pixel<image.height();y_pixel++) {
        for(int x_pixel = 0;x_pixel<image.width();x_pixel++) {
            // Datas for this pixel
            scls::Fraction x = base->canonical_x_to_base_x(x_pixel);
            scls::Fraction y = base->canonical_y_to_base_y(image.height() - y_pixel);

            double current_value = t * x.to_double() * std::exp(-(x.to_double() * x.to_double() + y.to_double() * y.to_double()));
            if(current_value > 0 ){image.set_pixel(x_pixel, y_pixel, scls::Color(255.0, 255.0 - 550.0 * current_value, 255.0 - 550.0 * current_value));}
            else{image.set_pixel(x_pixel, y_pixel, scls::Color(255.0 - 550.0 * -current_value, 255.0 - 550.0 * -current_value, 255.0));}

            /*
            scls::Fraction current_value = *formula->replace_unknowns("x", x).get()->replace_unknowns("y", y).get()->value<scls::Fraction>();
            if(current_value > 0 ){image.set_pixel(x_pixel, y_pixel, scls::Color(100.0 * current_value.to_double(), 0, 0));}
            else{image.set_pixel(x_pixel, y_pixel, scls::Color(0, 0, 100.0 * -current_value.to_double()));}
            //*/
        }
    }
}

void van_der_pol_oscillator(scls::Physic_Object* object, scls::Formula_Base* formula_x, scls::Formula_Base* formula_y, double delta_time) {
	double current_x = object->attached_transform()->x();
	double current_y = object->attached_transform()->y();
	double current_x_velocity = object->attached_transform()->velocity_x();
	double current_y_velocity = object->attached_transform()->velocity_y();

	// Get the needed vector
	double w0 = 1;
	double current_value_x = w0 * (1 - current_x * current_x) * current_x_velocity - w0 * w0 * current_x;
	double current_value_y = w0 * (1 - current_y * current_y) * current_y_velocity - w0 * w0 * current_y;
	object->apply_force(scls::Point_2D(current_value_x, current_value_y) * delta_time);
}

void draw_triangle_from_middle_and_rotation(scls::Image img, scls::Point_2D position, double rotation) {
    double height = 50;
    double side = std::sqrt(height * height + (height / 2.0) * (height / 2.0)) / 2.0;
    rotation -= 90;

    // Get the points
    scls::Point_2D left = scls::Point_2D(-side / 2.0, -height / 2.0);
    scls::Point_2D right = scls::Point_2D(side / 2.0, -height / 2.0);
    scls::Point_2D top = scls::Point_2D(0, height / 2.0);
    left.rotate(-rotation);right.rotate(-rotation);top.rotate(-rotation);
    left += position;right += position;top += position;

    // Draw the form
    img.fill_form({left, right, top}, scls::Color(255, 0, 0));
}

double temp_v = 0;
scls::Complex temp(scls::Complex c){return (c - scls::Complex(temp_v)) * (c - scls::Complex(-temp_v)) * (c - scls::Complex(0, temp_v)) * (c - scls::Complex(0, -temp_v));}

int main(int argc, char* argv[]) {
    // Command
    if(argc > 1){return command(argc, argv);}

    //std::shared_ptr<scls::__Balise_Container> b = std::make_shared<scls::__Balise_Container>();b.get()->__load_built_in_balises_html();
    //std::shared_ptr<scls::XML_Text_Base> t = scls::xml(b, "<math>4 * 5 + 2x - 2, <mfrac><mrow>f'(c) - f'(a)</mrow><mrow>2 * (c - a)</mrow></mfrac> = <mfrac><mrow>f''(d) * (c - a)</mrow><mrow>2 * (c - a)</mrow></mfrac> = <mfrac><mrow>f''(d)</mrow><mrow>2</mrow></mfrac></math>");
    //scls::format_math(t);
    //std::cout << "U " << t.get()->full_text() << std::endl;
    //return 0;

    /*std::shared_ptr<scls::Transform_Object_2D> transform = std::make_shared<scls::Transform_Object_2D>();
    scls::Physic_Engine engine;
    std::shared_ptr<scls::Physic_Object> t = engine.new_physic_object(transform);
    t.get()->set_static(false);t.get()->set_use_gravity(false);t.get()->set_velocity(scls::Point_2D(20, 1));
    transform.get()->set_scale_x(0.1);
    transform.get()->set_scale_y(0.1);
    transform.get()->set_x(0);
    transform.get()->set_y(0);

    std::shared_ptr<scls::Plane_Base> b = std::make_shared<scls::Plane_Base>(scls::Plane_Base::base_for_image(1000, 1000, 100, 100));
    scls::Image image = scls::Image(1000, 1000, scls::Color(255, 255, 255));
    scls::Turtle turtle = scls::Turtle(image);
    turtle.set_pen_size(10);turtle.pen_up();turtle.go_to_object(transform.get(), b.get());turtle.pen_down();
    turtle.add_action_follow(transform, b);

    std::shared_ptr<scls::Formula_Base> formula_x = scls::string_to_algebra_element<scls::Formula_Base>("-y");
    std::shared_ptr<scls::Formula_Base> formula_y = scls::string_to_algebra_element<scls::Formula_Base>("x");//*/

    /*

    scls::Video_Encoder enc = scls::Video_Encoder(std::string("./tests/t.mp4"), 15, 1080, 1920);
    for(int i=0;i<420;i++) {
        //engine.update_physic(0.02);
        //turtle.update_actions(0.02);
        //van_der_pol_oscillator(t.get(), formula_x.get(), formula_y.get(), 0.02);

        //scls::Image current_image = image.copy_image();
        //draw_triangle_from_middle_and_rotation(current_image, turtle.position(), turtle.rotation() * SCLS_RADIANS_TO_ANGLE);
        temp_v = (static_cast<double>(i) / 300.0) * 5.0;
        enc.write_video_frame(scls::function_complex_to_module_image(&temp, 1080, 1920));
        enc.go_to_next_frame();
    }
    enc.close_encoding();

    image.save_png("tests/l.png");
    return 0;//*/

	pleos::Pleos_Window window(900, 600, argv[0]);
    window.load_from_xml("assets/window.txt");
    pleos::Hub_Page* hub = window.hub();
    hub->handle_saasf();

    while(window.run()) {
        window.update_event();
        window.update();

        window.render();
    }

    /*double branches = 8;
    double center_x = 0;
    double center_y = 0;
    double r_outer = 4;
    double r_inner = 3;
    scls::Vector_Base_2D p = scls::Vector_Base_2D(50 * cos(0.5), 50 * sin(0.5), -50 * sin(0.5), 50 * cos(0.5), 500, 500);
    std::vector<scls::Point_2D> points = std::vector<scls::Point_2D>(branches * 2);
    const double angle_step = SCLS_PI / branches;
    int i = 0;
    while (i < branches * 2) {
        // On commence à -PI/2 pour que la première pointe soit vers le haut
        double angle  = static_cast<double>(i) * angle_step;
        double radius = (i % 2 == 0) ? r_outer : r_inner;

        double x = center_x + radius * std::cos(angle);
        double y = center_y + radius * std::sin(angle);
        points[i] = scls::Point_2D(1000 - p.base_to_canonical_x(x, y), p.base_to_canonical_y(x, y));
        ++i;
    }

    scls::Image img = scls::Image(1000, 1000);
    img.fill_form(points, scls::Color(255, 0, 0));
    scls::draw_grid(img, &p);
    img.save_png("tests/f.png");//*/

    /*std::shared_ptr<scls::Formula_Base> function = scls::string_to_algebra_element<scls::Formula_Base>("(x*x)/4+x/2-1");

	int duration = 12;
	scls::Video_Encoder enc = scls::Video_Encoder(std::string("./tests/t.mp4"), duration, 1080, 1920);
    std::shared_ptr<scls::Formula_Base> f = scls::string_to_algebra_element<scls::Formula_Base>("(1/4) * x + 2");
    for(int i = 0;i<duration*60;i++) {
        scls::Image image = scls::Image(1080, 1920, scls::Color(255, 255, 255));
        scls::Plane_Base p = scls::Plane_Base(100, 100, image.width() / 2, image.height() / 2);
        scls::draw_grid(image, &p);
        if(i <= 600){scls::draw_function_integral_darboux_sub(image, function.get(), &p, -4, 4, 1 + (i/6.0));}
        else{scls::draw_function_integral_darboux_sub(image, function.get(), &p, -4, 4, 101);}
        scls::draw_function_graph(image, function.get(), &p, 0, 1000);

        enc.write_video_frame(image);
        enc.go_to_next_frame();
    }
    enc.close_encoding();//*/

    /*int duration = 10;
    scls::Video_Encoder enc = scls::Video_Encoder(std::string("./tests/t.mp4"), duration, 1000, 1000);
    std::shared_ptr<scls::Formula_Base> f = scls::string_to_algebra_element<scls::Formula_Base>("(1/4) * x + 2");
    for(int i = 0;i<duration*60;i++) {
        double branches = 8;
        double center_x = 500;
        double center_y = 500;
        double r_outer = 200;
        double r_inner = 150;
        double v = (static_cast<double>(i) / 60.0);
        double v_2 = (static_cast<double>(i) / 60.0);
        if(v < 0.1){v=0.1;}
        if(v_2 < 0.1){v_2=0.1;}

        if(i > 240.0){v = 0;}
        else if(i > 180.0){v = -50 + 50 * (v - 3);}
        else if(i > 60.0){v = 50 - 50 * (v - 1);}
        else{v = v * 50;}

        if(i > 480.0){v_2 = 0;}
        else if(i > 420.0){v_2 = -50 + (v_2 - 7) * 50;}
        else if(i > 300.0){v_2 = 50 - (v_2 - 5) * 50;}
        else if(i > 240.0){v_2 = (v_2 - 4) * 50;}
        else{v_2 = 0;}

        scls::Vector_Base p = scls::Vector_Base(50, v_2, v, 50, 500, 500);
        std::vector<scls::Point_2D> points = std::vector<scls::Point_2D>(branches * 2);
        const double angle_step = SCLS_PI / branches;
        for (int i = 0; i < branches * 2; ++i) {
            // On commence à -PI/2 pour que la première pointe soit vers le haut
            double angle  = static_cast<double>(i) * angle_step;
            double radius = (i % 2 == 0) ? r_outer : r_inner;

            double x = center_x + radius * std::cos(angle);
            double y = center_y + radius * std::sin(angle);
            points[i] = scls::Point_2D(500 - p.canonical_to_base_x(x, y) * 50, 500 + p.canonical_to_base_y(x, y) * 50);
        }

        scls::Image img = scls::Image(1000, 1000);
        scls::draw_grid(img, &p);
        img.fill_form(points, scls::Color(255, 0, 0));

        scls::Image img = scls::Image(1000, 1000);
        scls::Vector_Base p = scls::Vector_Base(50, 0, 0, 50, 500, 500);
        scls::draw_grid(img, &p);
        scls::draw_function_graph(img, f.get(), &p, -1000, -10.0 + (static_cast<double>(i) / 60.0) * 2.0);
        img.save_png("tests/f.png");

        enc.write_video_frame(img);
        enc.go_to_next_frame();
    }
    enc.close_encoding();//*/

    return 0;
}
