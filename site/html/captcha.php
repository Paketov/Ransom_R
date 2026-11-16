<?php


include_once "config.php";


putenv('GDFONTPATH=' . realpath('.'));

session_start();
generate_captcha();
exit();

function imagelinethick($image, $x1, $y1, $x2, $y2, $color, $thick = 1) {
    if ($thick == 1) {
        return imageline($image, $x1, $y1, $x2, $y2, $color);
    }
    $t = $thick / 2 - 0.5;
    if ($x1 == $x2 || $y1 == $y2)
        return imagefilledrectangle($image, round(min($x1, $x2) - $t), round(min($y1, $y2) - $t), round(max($x1, $x2) + $t), round(max($y1, $y2) + $t), $color);
    $k = ($y2 - $y1) / ($x2 - $x1);
    $a = $t / sqrt(1 + pow($k, 2));
    $points = array(
        round($x1 - (1+$k)*$a), round($y1 + (1-$k)*$a),
        round($x1 - (1-$k)*$a), round($y1 - (1+$k)*$a),
        round($x2 + (1+$k)*$a), round($y2 - (1-$k)*$a),
        round($x2 + (1-$k)*$a), round($y2 + (1+$k)*$a),
    );
    imagefilledpolygon($image, $points, 4, $color);
    return imagepolygon($image, $points, 4, $color);
}


function generate_captcha() {
    global $configData;

    $captcha = 'ABCDEFGHJKLMNPQRSTUVWXYZ123456789abcdefhkmnprstuvwxyz';
    $captcha = substr(str_shuffle($captcha), 0, 6);

    $_SESSION['captcha'] = $captcha;

    $font_size = 40;
    $img_height = 70;
    $img_width = 220;
    $font_name = $configData['captcha_font_name'];

    $image = imagecreate($img_width, $img_height);
    imagecolorallocate($image, rand(230, 255), rand(230, 255), rand(230, 255));
    for($i = 0; $i < 2; $i++){
        imagelinethick(
            $image,
            0,
            rand(0,$img_height),
            $img_width,
            rand(0,$img_height),
            imagecolorallocate($image, rand(0, 200), rand(0, 200), rand(0, 200)),
            $img_height/2
        );
    }

    $text_color = imagecolorallocate($image, rand(0, 150), rand(0, 150), rand(0, 150));
    imagettftext($image, $font_size, rand(-4,4), 0, 50, $text_color, $font_name, $captcha);
    for($i = 0; $i < 3; $i++){
        rand(0,$img_height);
        imagelinethick($image, 0, rand(0,$img_height), $img_width,rand(0,$img_height),  $text_color, 2.5);
    }

    header("Cache-Control: no-store, no-cache, must-revalidate");
    header('Content-type: image/png');

    imagepng($image);
    imagedestroy($image);
}

?>