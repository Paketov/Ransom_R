<?php

include_once "config.php";


echo(json_encode( ["dest_wallet" => $configData['dest_wallet'], "min_amount_btc" => $configData['min_amount_btc'], "min_amount_usd" => $configData['min_amount_usd']]));


?>