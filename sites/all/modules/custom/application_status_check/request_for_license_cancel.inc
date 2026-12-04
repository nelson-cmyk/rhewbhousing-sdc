<?php 
function request_for_license_cancel($form, &$form_state, $app_id = '', $app_status = '', $uid = '', $off_detail_id = ''){
    global $user, $user_role; 
    $form = array();
    //$flat_id = decrypt_url($allotment_flat_id);
    $online_application_id = decrypt_url($app_id);
    // echo $flat_id;die;
    $query = db_select('housing_applicant', 'ha');
    $query->innerJoin('housing_applicant_official_detail', 'haod','haod.housing_applicant_id = ha.housing_applicant_id');
    $query->innerJoin('housing_online_application', 'hoa','hoa.applicant_official_detail_id = haod.applicant_official_detail_id');
    $query->innerJoin('housing_flat_occupant', 'hfo','hfo.online_application_id = hoa.online_application_id');
    $query->innerJoin('housing_flat', 'hf','hf.flat_id = hfo.flat_id');
    $query->innerJoin('housing_block', 'hb','hb.block_id = hf.block_id');
    $query->innerJoin('housing_estate', 'he','he.estate_id = hf.estate_id');
    $query->innerJoin('housing_flat_type', 'hft','hft.flat_type_id = hf.flat_type_id');
    $query->innerJoin('housing_flat_occupant', 'hfo','hfo.online_application_id = hoa.online_application_id');

    $query->fields('hf', array('flat_no','floor','flat_id'));
    $query->fields('hb', array('block_name'));
    $query->fields('he', array('estate_name'));
    $query->fields('hft', array('flat_type'));
    $query->fields('ha', array('applicant_name'));
    $query->fields('hoa', array('application_no','applicant_official_detail_id'));
    $query->fields('haod', array('uid'));
    $query->condition('hoa.online_application_id',$online_application_id);

    $result = $query->execute();
    $data = $result->fetchObject();



    $query1 = db_select('housing_process_flow', 'hpf');
    $query1->fields('hpf', array('remarks'));
    $query1->condition('hpf.online_application_id', $online_application_id);
    $query1->condition('hpf.short_code', 'license_cancel_subdiv');
    $query1->orderBy('hpf.id', 'DESC');
    $query1->range(0, 1);

    $latest_cancel_remark = $query1->execute()->fetchField();

    $output =   '<div class="table-bottom">
                    <table class="table table-list">
                        <tr>
                            <th colspan="100%" style="border: 1px solid; border-color: white; background: none repeat scroll 0 0 #0a8bd6dc;color:white;text-align: center;font-size: 18px;line-height: 24px; font-weight: normal;font-family: "Dosis",Arial,Verdana,serif;" class="first">Applicant & Flat Information</th>
                            
                        </tr>
                        <tr>
                            <td>Applicant Name :</td>
                            <td colspan="2" style="text-align: center;">'.$data->applicant_name.'</td>
                        </tr>
                        <tr>
                            <td>Application No :</td>
                            <td colspan="2" style="text-align: center;">'.$data->application_no.'</td>
                        </tr>
                        <tr>
                            <td>Estate Name :</td>
                            <td colspan="2" style="text-align: center;">'.$data->estate_name.'</td>
                        </tr>
                        <tr>
                            <td>Block :</td>
                            <td colspan="2" style="text-align: center;">'.$data->block_name.'</td>
                        </tr>
                        <tr>
                            <td>Flat Type :</td>
                            <td colspan="2" style="text-align: center;">'.$data->flat_type.'</td>
                        </tr>
                         <tr>
                            <td>Flat No.:</td>
                            <td colspan="2" style="text-align: center;">'.$data->flat_no.'</td>
                        </tr>
                    </table>
                </div>';


    $form['flat_info'] = array(
        '#type' => 'markup',
        '#markup' => $output
    );
    $form['subdiv_remarks'] = array(
        '#type' => 'markup',
        '#markup' => $output2,
        
    );
    $form['online_application_id'] = array(
        '#type' => 'hidden',
        '#value' => $online_application_id, 
        );
    $form['applicant_official_detail_id'] = array(
        '#type' => 'hidden',
        '#value' => $data->applicant_official_detail_id, 
        );
    $form['flat_id'] = array(
        '#type' => 'hidden',
        '#value' => $data->flat_id, 
        );
    $form['uid'] = array(
        '#type' => 'hidden',
        '#value' => $data->uid, 
        );

    if($user_role == 7){
        $query2 = db_select('housing_process_flow', 'hpf');
        $query2->fields('hpf', array('remarks'));
        $query2->condition('hpf.online_application_id', $online_application_id);
        $or = db_or()
        ->condition('hpf.short_code', 'license_extended')
        ->condition('hpf.short_code', 'license_cancel_subdiv')
        ->condition('hpf.short_code', 'license_cancel_div')
        ->condition('hpf.short_code', 'license_cancel_ca');
        $query2->condition($or);
        
        $remark_arr = $query2->execute()->fetchAll();
        // echo "<pre>";print_r($remark_arr);die;
        $latest_remark = !empty($remark_arr[0]->remarks) ? check_plain($remark_arr[0]->remarks)  : '';
        $latest_subdiv_remark = !empty($remark_arr[1]->remarks) ? check_plain($remark_arr[1]->remarks)  : '';
        $latest_div_remark = !empty($remark_arr[2]->remarks) ? check_plain($remark_arr[2]->remarks)  : '';
        $latest_ca_remark = !empty($remark_arr[3]->remarks) ? check_plain($remark_arr[3]->remarks)  : '';
        // echo $latest_subdiv_remark;die;
        if (!empty($latest_subdiv_remark) && empty($latest_ca_remark) && empty($latest_div_remark)) {

            $output2 =   '<div class="table-bottom">
                    <table class="table table-list">
                        <tr>
                            <th colspan="100%" style="border: 1px solid; border-color: white; background: none repeat scroll 0 0 #0a8bd6dc;color:white;text-align: center;font-size: 18px;line-height: 24px; font-weight: normal;font-family: "Dosis",Arial,Verdana,serif;" class="first">Current Status</th>
                            
                        </tr>
                         <tr>
                            <td>Sub Division Remarks :</td>
                            <td colspan="2" style="text-align: center;">'.$latest_subdiv_remark.'</td>
                        </tr>
                        <tr>
                            <td>Current Status :</td>
                            <td colspan="2" style="text-align: center;">Forwarded to Division</td>
                        </tr>
                        
                    </table>
                </div>';
            $form['subdiv_remarks'] = array(
                '#type' => 'markup',
                '#markup' => $output2,
            
            );

        }else if(!empty($latest_div_remark) && !empty($latest_ca_remark)){
            
            $output2 =   '<div class="table-bottom">
                    <table class="table table-list">
                        <tr>
                            <th colspan="100%" style="border: 1px solid; border-color: white; background: none repeat scroll 0 0 #0a8bd6dc;color:white;text-align: center;font-size: 18px;line-height: 24px; font-weight: normal;font-family: "Dosis",Arial,Verdana,serif;" class="first">Current Status</th>
                            
                        </tr>
                        <tr>
                            <td>Sub Division Remarks :</td>
                            <td colspan="2" style="text-align: center;">'.$latest_subdiv_remark.'</td>
                        </tr>
                        <tr>
                            <td>Division Remarks :</td>
                            <td colspan="2" style="text-align: center;">'.$latest_div_remark.'</td>
                        </tr>
                        <tr>
                            <td>Competent Authority Remarks :</td>
                            <td colspan="2" style="text-align: center;">'.$latest_ca_remark.'</td>
                        </tr>
                        <tr>
                            <td>Current Status :</td>
                            <td colspan="2" style="text-align: center;">NOC Issuance Completed</td>
                        </tr>
                        
                    </table>
                </div>';
            $form['div_remarks'] = array(
                '#type' => 'markup',
                '#markup' => $output2,
            
            );
        } else {
            $form['sub_div_remarks'] = array(
                '#title' => t('Sub Division Remarks'),
                '#type' => 'textarea',
                '#required' => TRUE,
                '#attributes' => array(
                'class' => array('form-control'),
                ),
            );
        }

       
        $form['subdiv_remarks'] = array(
            '#type' => 'markup',
            '#markup' => $output2,
            
        );
        $form['div_remarks'] = array(
            '#type' => 'hidden',
            '#value' => ''
        );

        $form['ca_remarks'] = array(
            '#type' => 'hidden',
            '#value' => ''
        );

    }else if($user_role == 8){
        $subdiv_remark = !empty($latest_cancel_remark) ? check_plain($latest_cancel_remark)  : 'NA';
        
        $form['subdiv_remarks'] = array(
        '#type' => 'markup',
        '#markup' => '<span style="color: #0a5bdc; font-weight: bold;">Sub Division Remarks: </span>' .
                         '<span style="color: #d9534f; font-weight: bold;">' . $subdiv_remark . '</span>',
            //'#prefix' => '<div style="color: #0a5bdc; font-weight: bold;">',
        '#prefix' => '<div style="color: #0a5bdc; font-weight: bold;">',
        '#suffix' => '</div>',
        );

        $query2 = db_select('housing_process_flow', 'hpf');
        $query2->fields('hpf', array('remarks'));
        $query2->condition('hpf.online_application_id', $online_application_id);
        $or = db_or()
        ->condition('hpf.short_code', 'license_cancel_subdiv')
        ->condition('hpf.short_code', 'license_cancel_div')
        ->condition('hpf.short_code', 'license_cancel_ca');
        $query2->condition($or);
        
        $remark_arr = $query2->execute()->fetchAll();
        $latest_subdiv_remark = !empty($remark_arr[0]->remarks) ? check_plain($remark_arr[0]->remarks)  : '';
        $latest_div_remark = !empty($remark_arr[1]->remarks) ? check_plain($remark_arr[1]->remarks)  : '';
        $latest_ca_remark = !empty($remark_arr[2]->remarks) ? check_plain($remark_arr[2]->remarks)  : '';

        
       if (!empty($latest_div_remark) && empty($latest_ca_remark)) {

            $output2 =   '<div class="table-bottom">
                    <table class="table table-list">
                        <tr>
                            <th colspan="100%" style="border: 1px solid; border-color: white; background: none repeat scroll 0 0 #0a8bd6dc;color:white;text-align: center;font-size: 18px;line-height: 24px; font-weight: normal;font-family: "Dosis",Arial,Verdana,serif;" class="first">Current Status</th>
                            
                        </tr>
                         <tr>
                            <td>Sub Division Remarks :</td>
                            <td colspan="2" style="text-align: center;">'.$latest_subdiv_remark.'</td>
                        </tr>
                        <tr>
                            <td>Division Remarks :</td>
                            <td colspan="2" style="text-align: center;">'.$latest_div_remark.'</td>
                        </tr>
                        <tr>
                            <td>Current Status :</td>
                            <td colspan="2" style="text-align: center;">Forwarded to Competent Authority</td>
                        </tr>
                        
                    </table>
                </div>';
            $form['div_remarks'] = array(
                '#type' => 'markup',
                '#markup' => $output2,
            
            );

        }else if(!empty($latest_div_remark) && !empty($latest_ca_remark)){
            
            $output2 =   '<div class="table-bottom">
                    <table class="table table-list">
                        <tr>
                            <th colspan="100%" style="border: 1px solid; border-color: white; background: none repeat scroll 0 0 #0a8bd6dc;color:white;text-align: center;font-size: 18px;line-height: 24px; font-weight: normal;font-family: "Dosis",Arial,Verdana,serif;" class="first">Current Status</th>
                            
                        </tr>
                        <tr>
                            <td>Sub Division Remarks :</td>
                            <td colspan="2" style="text-align: center;">'.$latest_subdiv_remark.'</td>
                        </tr>
                        <tr>
                            <td>Division Remarks :</td>
                            <td colspan="2" style="text-align: center;">'.$latest_div_remark.'</td>
                        </tr>
                        <tr>
                            <td>Competent Authority Remarks :</td>
                            <td colspan="2" style="text-align: center;">'.$latest_ca_remark.'</td>
                        </tr>
                        <tr>
                            <td>Current Status :</td>
                            <td colspan="2" style="text-align: center;">NOC Issuance Completed</td>
                        </tr>
                        
                    </table>
                </div>';
            $form['div_remarks'] = array(
                '#type' => 'markup',
                '#markup' => $output2,
            
            );
        } else {
            $form['div_remarks'] = array(
                '#title' => t('Division Remarks'),
                '#type' => 'textarea',
                '#required' => TRUE,
                '#attributes' => array(
                'class' => array('form-control'),
                ),
            );
        }

        $form['ca_remarks'] = array(
            '#type' => 'hidden',
            '#value' => ''
        );
        
    }else if($user_role == 6){
        $query1 = db_select('housing_process_flow', 'hpf');
        $query1->fields('hpf', array('remarks'));
        $query1->condition('hpf.online_application_id', $online_application_id);
        $or = db_or()
        ->condition('hpf.short_code', 'license_cancel_subdiv')
        ->condition('hpf.short_code', 'license_cancel_div')
        ->condition('hpf.short_code', 'license_cancel_ca');
        

        $query1->condition($or);
        
        $remark_arr = $query1->execute()->fetchAll();
        $latest_subdiv_remark = !empty($remark_arr[0]->remarks) ? check_plain($remark_arr[0]->remarks)  : 'NA';
        $latest_div_remark = !empty($remark_arr[1]->remarks) ? check_plain($remark_arr[1]->remarks)  : 'NA';
        $latest_ca_remark = !empty($remark_arr[1]->remarks) ? check_plain($remark_arr[2]->remarks)  : '';

        // echo "<pre>";print_r($latest_ca_remark);die;

        
        if (!empty($latest_ca_remark)) {
           $output2 =   '<div class="table-bottom">
                    <table class="table table-list">
                        <tr>
                            <th colspan="100%" style="border: 1px solid; border-color: white; background: none repeat scroll 0 0 #0a8bd6dc;color:white;text-align: center;font-size: 18px;line-height: 24px; font-weight: normal;font-family: "Dosis",Arial,Verdana,serif;" class="first">Current Status</th>
                            
                        </tr>
                        <tr>
                            <td>Sub Division Remarks :</td>
                            <td colspan="2" style="text-align: center;">'.$latest_subdiv_remark.'</td>
                        </tr>
                        <tr>
                            <td>Division Remarks :</td>
                            <td colspan="2" style="text-align: center;">'.$latest_div_remark.'</td>
                        </tr>
                        <tr>
                            <td>Competent Authority Remarks :</td>
                            <td colspan="2" style="text-align: center;">'.$latest_ca_remark.'</td>
                        </tr>
                        <tr>
                            <td>Current Status :</td>
                            <td colspan="2" style="text-align: center;">License Cancellation Completed</td>
                        </tr>
                        
                    </table>
                </div>';
            $form['div_remarks'] = array(
                '#type' => 'markup',
                '#markup' => $output2,
            
            );

        }else{

            $form['subdiv_remarks'] = array(
            '#type' => 'markup',
            '#markup' => '<span style="color: #0a5bdc; font-weight: bold;">Sub Division Remarks: </span>' .
                         '<span style="color: #d9534f; font-weight: bold;">' . $latest_subdiv_remark . '</span>',
            '#prefix' => '<div style="color: #0a5bdc; font-weight: bold;">',
            '#suffix' => '</div>',
            );
            $form['div_remarks'] = array(
            '#type' => 'markup',
            '#markup' => '<span style="color: #0a5bdc; font-weight: bold;">Division Remarks: </span>' .
                         '<span style="color: #d9534f; font-weight: bold;">' . $latest_div_remark . '</span>',
            '#prefix' => '<div style="color: #0a5bdc; font-weight: bold;">',
            '#suffix' => '</div>',
            );
            $form['ca_remarks'] = array(
            '#title' => t('Competent Authority Remarks:'),
            '#type' => 'textarea',
            '#required' => TRUE,
            '#attributes' => array('class' => array('form-control'))
            );
        }

       
        
    }else{
        $form['subdiv_remarks'] = array(
            '#type' => 'markup',
            '#value' => t('Remarks of the Sub division end')
        );

        $form['div_remarks'] = array(
            '#type' => 'markup',
            '#value' => t('Remarks of the Division end')
        );
        $form['ca_remarks'] = array(
            '#type' => 'markup',
            '#value' => t('Remarks of the CA end')
        );
    }
    
    // // echo $latest_remark_div;die;
    // if (empty($latest_div_remark) && empty($latest_ca_remark) && empty($latest_subdiv_remark)) {
    //     if($user_role == 6){
    //         $form['save_btn'] = array(
    //             '#type' => 'submit',
    //             '#value' => 'Submit',
    //         );
    //     }else if($user_role == 8){
    //         $form['save_btn'] = array(
    //             '#type' => 'submit',
    //             '#value' => 'Forward to Competent Authority',
    //         );
    //     }
            
       
        
    // }
    // echo $latest_div_remark;die;

    if($user_role == 6 && empty($latest_ca_remark)){
        $form['save_btn'] = array(
                '#type' => 'submit',
                '#value' => 'Submit', 
                '#attributes' => array(
                'class' => array('btn', 'btn-success'),
              ),
            );
            
    }else if($user_role == 8 && empty($latest_div_remark)){
         $form['save_btn'] = array(
                '#type' => 'submit',
                '#value' => 'Forward to Competent Authority',
                '#attributes' => array(
                'class' => array('btn', 'btn-success'),
              ),
            );
    }else if($user_role == 7 && empty($latest_subdiv_remark)){
        $form['save_btn'] = array(
          '#type' => 'submit',
          '#value' => 'Forward to Division',
          '#attributes' => array(
            'class' => array('btn', 'btn-success'),
          ),
        );
    }

    return $form;
        
} 

function request_for_license_cancel_submit($form, &$form_state){
   global $user,$user_role;
    // echo "<pre>";print_r($form_state['values']);die;
   $online_application_id = $form_state['values']['online_application_id'];
   $applicant_official_detail_id = $form_state['values']['applicant_official_detail_id'];
   $uid = $form_state['values']['uid'];
   $flat_id = $form_state['values']['flat_id'];
   $subdiv_status_id = get_status_id('license_cancel_subdiv');
   $subdiv_remarks = $form_state['values']['sub_div_remarks'];

   $div_remarks = $form_state['values']['div_remarks'];
   $div_status_id = get_status_id('license_cancel_div');

   $ca_remarks = $form_state['values']['ca_remarks'];
   $ca_status_id = get_status_id('license_cancel_ca');

   if(!empty($form_state['values']['sub_div_remarks'])){
    $remarks = $subdiv_remarks;
    $short_code = 'license_cancel_subdiv';
    $status_id = $subdiv_status_id;
   }else if(!empty($form_state['values']['div_remarks'])){
    $remarks = $div_remarks;
    $short_code = 'license_cancel_div';
    $status_id = $div_status_id;
   }else if(!empty($form_state['values']['ca_remarks'])){
    $remarks = $ca_remarks;
    $short_code = 'license_cancel_ca';
    $status_id = $ca_status_id;
   }

 

    if($user_role == 6){
      $status_updation_arr  = array();
      $status_updation_arr['status']  =  'license_cancel_ca';
      $status_updation_arr['date_of_verified']  =  date('Y-m-d H:i:s');

      db_update('housing_online_application')
                    ->fields($status_updation_arr)
                    ->condition('online_application_id', $online_application_id)
                    ->execute();

      $app_official_detail_status_update_arr['is_active']  =  0;
      db_update('housing_applicant_official_detail')
        ->fields($app_official_detail_status_update_arr)
        ->condition('applicant_official_detail_id', $applicant_official_detail_id, '=')
        ->execute();

      $status_id = get_status_id('license_cancel_ca'); 
     
      $insert_housing_process_flow = array(
                                    'online_application_id' => $online_application_id,
                                    'status_id' => $status_id,
                                    'created_at' => date('Y-m-d H:i:s'),
                                    'uid' => $user->uid,
                                    'short_code' => 'license_cancel_ca',
                                    'remarks' => $remarks
      );
      db_insert('housing_process_flow')
          ->fields($insert_housing_process_flow)
          ->execute();
      
      $insert_housing_auto_cancellation = array(
                                    'uid' => $uid,
                                    'online_application_id' => $online_application_id,
                                    'cancellation_type' => 'license',
                                    'type' => 'manual cancel'
      );

      db_insert('housing_auto_cancellation')
          ->fields($insert_housing_auto_cancellation)
          ->execute();

      $update_flat_occupant_cancellation = array(
        'cancellation_extension_status' => 'license_cancel_ca',
        'cancellation_extension_date' => date('Y-m-d H:i:s')
      );

        db_update('housing_flat_occupant')
                      ->fields($update_flat_occupant_cancellation)
                      ->condition('online_application_id', $online_application_id, '=')
                      ->execute(); 

        $update_flat_vacancy = array(
                'flat_status_id' => 1,
                'modified_by_uid' => $user->uid // Added by Subham dt.11-06-2026
        );

        db_update('housing_flat')
                ->fields($update_flat_vacancy)
                ->condition('flat_id', $flat_id, '=')
                ->execute();  
        // echo "<pre>";print_r($update_flat_vacancy);die;
    }else{
        $process_flow_arr = array(
            'online_application_id' => $online_application_id,
            'status_id' => $status_id,
            'created_at' => date('Y-m-d H:i:s'),
            'uid' => $user->uid,
            'short_code' => $short_code, 
            'remarks' => $remarks,
        );
             // echo "<pre>";print_r($process_flow_arr);die;
            db_insert('housing_process_flow')->fields($process_flow_arr)->execute();
        }

        if(!empty($form_state['values']['sub_div_remarks'])){
            drupal_set_message(t('Sub Division Remarks Added Successfully.'));
        }else if(!empty($form_state['values']['div_remarks'])) {
            drupal_set_message(t('Division Remarks Added Successfully.'));
        }else if(!empty($form_state['values']['ca_remarks'])){
            drupal_set_message(t('Competent Authority Remarks Added Successfully.'));
        }          
        $app_status = $short_code;
    drupal_goto('/view-cancelled-license');
   

}
