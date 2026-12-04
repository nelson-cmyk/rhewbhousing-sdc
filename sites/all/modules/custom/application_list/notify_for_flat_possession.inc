<?php

function notify_for_flat_possession($form, &$form_state) {
  $form = array();

  // get extended data for notifying applicants for flat possession
  $query = db_select('housing_online_application', 'hoa');
  $query->fields('hoa', array('online_application_id','status','application_no'));
  $query->innerJoin('housing_applicant_official_detail', 'haod', 'hoa.applicant_official_detail_id = haod.applicant_official_detail_id');
  $query->fields('haod', array('applicant_official_detail_id','hrms_id'));
  $query->innerJOin('housing_applicant','ha','haod.housing_applicant_id = ha.housing_applicant_id');  
  $query->fields('ha', array('housing_applicant_id','applicant_name','mobile_no'));
  $query->leftJoin('housing_license_application', 'hla', 'hla.online_application_id = hoa.online_application_id');
  $query->fields('hla', array());
  $query->innerJoin('rhe_flat_detail_info', 'vrfdi', 'vrfdi.flat_id = hla.allotment_flat_id'); // rhe_flat_detail_info is the view table data
  $query->fields('vrfdi', array());
  $query->innerJoin('housing_occupant_license', 'hol','hol.license_application_id = hla.license_application_id');
  $query->fields('hol', array('license_issue_date'));

  $query->condition('hoa.status', 'license_extended');
  $result = $query->execute();

  $header = array(
    'serial_no' => array('data' => 'Serial No.'),
    'applicant_name' => array('data' => 'Name') ,
    'application_no' => array('data' => 'Application No.','width'=>'10%'),
    'hrms_id' => array('data' => 'HRMS ID'),
    'license_generate_date' => array('data' => 'License Generated on','width'=>'15%'),
    'flat_info' => array('data' => 'Flat Information','width'=>'20%'),
    'extension_reason' => array('data' => 'Extension Reason'),
    'action' => array('data' => 'Action'),
  );

  // $rows =array();
  $output = '';
  $sl = 1;
  while($data = $result->fetchObject()) {

    // get the reason for license extension
    $extension_reason = '';
    $query_extension = db_select('housing_license_offer_letter_extension', 'hle');
    $query_extension->fields('hle', array('reason_for_extension','reason_for_extension_other'));
    $query_extension->condition('hle.online_application_id', $data->online_application_id);
    $query_extension->condition('hle.status', 'license_extended');
    $query_extension->orderBy('hle.id', 'DESC');
    $extension_result = $query_extension->execute();
    if ($extension_data = $extension_result->fetchObject()) {
      $extension_reason = ucwords(str_replace('_', ' ', $extension_data->reason_for_extension));
      if ($extension_reason == 'other') {
        $extension_reason = $extension_data->reason_for_extension_other;
      }
    }

    $fields[] = $sl++; // Serial number
    $fields[] = $data->applicant_name;
    $fields[] = $data->application_no;
    $fields[] = $data->hrms_id;
    $fields[] = date('d/m/Y', strtotime($data->license_issue_date)); // This should be replaced with actual date from the database
    $fields[] = 'Flat no.: '.$data->block_name.'/'.$data->flat_no.', Floor : '.$data->floor.', at '.$data->estate_name;
    $fields[] = $extension_reason;
    $fields[] = l('Send SMS for Flat Possession', 'send-sms-for-flat-possession/'. encrypt_url($data->mobile_no) . '/' . encrypt_url($data->online_application_id).'/'.encrypt_url($data->allotment_flat_id), array('attributes' => array('class' => array('btn', 'btn-primary'))));
    
    $rows[] = $fields;
  }
  $variables = array(
    'attributes' => array('class'=>array('table table-list table-striped')),
    'header' => $header,
    'rows' => $rows,
    'sticky' => true,
    'empty' => t("No data found!") // The message to be displayed if table is empty
  );

  $output .= theme('datatable', $variables);

  $form['notify_for_flat_possession'] = array(
    '#type' => 'markup',
    '#markup' => $output,
  );
  

  return $form;
}

function send_sms_for_flat_possession($dest_no = '', $online_application_id = '', $allotment_flat_id = '') {
  global $user;
  $dest_no = decrypt_url($dest_no); 
  $online_application_id = decrypt_url($online_application_id);
  $allotment_flat_id = decrypt_url($allotment_flat_id);
  $estate_name = '';
  $block_name = '';
  $flat_no = '';

  if($online_application_id !=''){
    $query = db_select('housing_online_application', 'hoa');
    $query->fields('hoa', array('application_no'));
    $query->condition('hoa.online_application_id', $online_application_id);
    $result = $query->execute();
    if ($data = $result->fetchObject()) {
      $application_no = $data->application_no;
    }    
    // flat id info
    $query_flat = db_select('rhe_flat_detail_info', 'vrfdi');
    $query_flat->fields('vrfdi', array());
    $query_flat->condition('vrfdi.flat_id', $allotment_flat_id);
    $result_flat = $query_flat->execute();
    if ($data_flat = $result_flat->fetchObject()) {
      $block_name = $data_flat->block_name;
      $flat_no = $data_flat->flat_no;
      $estate_name = $data_flat->estate_name;
    }
  }

  if($dest_no !=''){
    $message = 'Dear Applicant, your allotted flat no - ' . $block_name.'/'.$flat_no. ' at ' . $estate_name . ' is ready for possession. You are requested to contact the respective RHE or Assistant Engineer.
  -Dept. of Housing, GoWB';
    $template_id = '1107177632662899726';
    // $dest_no = '8017090753';
    custom_sms_function($dest_no, $message, $template_id);
    // insert log in database
    $fields = array(
      'online_application_id' => $online_application_id,
      'mobile_no' => $dest_no,
      'notification_content' => $message,
      'login_uid' => $user->uid,
      'created' => date('Y-m-d H:i:s'),
    );
    db_insert('housing_notification_logs')
      ->fields($fields)
      ->execute();

    drupal_set_message('SMS sent successfully for application ID: ' . $application_no);
    drupal_goto('notify-for-flat-possession');
  }
  
}